#include "npcdb.hpp"
#include "settlement_boundaries.hpp"

#include <sqlite3.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>

namespace kcd2 {
namespace {

using DbHandle = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;
using StmtHandle = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

std::string placeholders(std::size_t n) {
    std::string s;
    for (std::size_t i = 0; i < n; ++i) {
        if (i) s += ",";
        s += "?";
    }
    return s;
}

[[noreturn]] void fail(sqlite3* db, const std::string& what) {
    throw std::runtime_error(what + ": " + sqlite3_errmsg(db));
}

void read_holder_lines(sqlite3* db, std::vector<Quest>& quests);
void read_brawlers(sqlite3* db, std::vector<Quest>& quests);
void read_clues(sqlite3* db, std::vector<Quest>& quests);
void read_household(sqlite3* db, std::vector<Quest>& quests);
std::vector<std::string> household_of(sqlite3* db, const std::string& guid);
void read_onward(sqlite3* db, std::vector<Quest>& quests, const std::set<std::string>& renamed);
void read_helper(sqlite3* db, std::vector<Quest>& quests, const std::set<std::string>& renamed);

}  // namespace

std::vector<Persona> read_personas(const std::string& db_path, const Filter& filter) {
    sqlite3* raw_db = nullptr;
    // Read-only so a half-written WAL from the Python name generator cannot be
    // damaged by opening it here.
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db(raw_db, &sqlite3_close);

    std::string sql =
        "SELECT n.soul_name, g.full_name, g.household_key, n.gender, COALESCE(n.is_named, 0), "
        "COALESCE(n.occupation, ''), n.soul_id, COALESCE(n.region, '') "
        "FROM generated_name g JOIN npc n USING (soul_id) ";

    // Filters are ANDed, and every value is bound in the order the clauses were
    // appended so the placeholders line up.
    std::vector<std::string> bound;
    const struct {
        const char* column;
        const std::vector<std::string>* values;
    } clauses[] = {
        {"n.settlement", &filter.settlements},
        {"g.household_key", &filter.households},
        {"n.soul_name", &filter.souls},
    };
    for (const auto& c : clauses) {
        if (c.values->empty()) continue;
        sql += bound.empty() ? "WHERE " : "AND ";
        sql += std::string(c.column) + " IN (" + placeholders(c.values->size()) + ") ";
        bound.insert(bound.end(), c.values->begin(), c.values->end());
    }

    // Sorting keeps the generated XML stable so a rebuild produces no diff when
    // the database has not changed.
    sql += "ORDER BY n.soul_name";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db.get(), "preparing query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);

    for (std::size_t i = 0; i < bound.size(); ++i) {
        sqlite3_bind_text(stmt.get(), static_cast<int>(i + 1), bound[i].c_str(), -1,
                          SQLITE_TRANSIENT);
    }

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };

    std::vector<Persona> out;
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        Persona p;
        p.soul_name = text(0);
        p.full_name = text(1);
        p.household_key = text(2);
        p.gender = text(3);
        p.game_named = sqlite3_column_int(stmt.get(), 4) != 0;
        p.beggar = text(5) == "beggar";
        p.soul_guid = text(6);
        p.level = level_for_region(text(7));
        if (!p.soul_name.empty() && !p.full_name.empty()) {
            out.push_back(std::move(p));
        }
    }
    if (rc != SQLITE_DONE) {
        fail(db.get(), "reading rows failed");
    }
    return out;
}

std::string level_for_region(const std::string& region) {
    if (region == "Kuttenberg region") return "kutnohorsko";
    if (region == "Trosky region") return "trosecko";
    if (region == "Monastery") return "klaster";
    return "";
}

std::vector<LocateSoul> read_locate_souls(const std::string& db_path, const Filter& filter) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db(raw_db, &sqlite3_close);

    const bool has_skald =
        sqlite3_table_column_metadata(db.get(), nullptr, "skald_character", "skald_character_name",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_kind =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "kind",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_display =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "display_name",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;

    std::string name_expr = "g.full_name";
    if (has_skald && has_display) {
        name_expr = "COALESCE(g.full_name, s.full_name, s.ui_name, n.display_name)";
    } else if (has_display) {
        name_expr = "COALESCE(g.full_name, n.display_name)";
    }

    std::string sql =
        "SELECT n.soul_name, " + name_expr + ", COALESCE(n.soul_id, ''), COALESCE(n.region, '') "
        "FROM npc n "
        "LEFT JOIN generated_name g USING (soul_id) ";
    if (has_skald) {
        sql += "LEFT JOIN skald_character s ON s.skald_character_name = n.skald_character_name ";
    }

    std::vector<std::string> bound;
    std::string where_prefix = "WHERE ";
    if (has_kind) {
        sql += "WHERE COALESCE(n.kind, 'human') = 'human' ";
        where_prefix = "AND ";
    }
    const struct {
        const char* column;
        const std::vector<std::string>* values;
    } clauses[] = {
        {"n.settlement", &filter.settlements},
        {"g.household_key", &filter.households},
        {"n.soul_name", &filter.souls},
    };
    for (const auto& c : clauses) {
        if (c.values->empty()) continue;
        sql += where_prefix;
        where_prefix = "AND ";
        sql += std::string(c.column) + " IN (" + placeholders(c.values->size()) + ") ";
        bound.insert(bound.end(), c.values->begin(), c.values->end());
    }
    sql += "ORDER BY n.soul_name";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db.get(), "preparing locate souls query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);

    for (std::size_t i = 0; i < bound.size(); ++i) {
        sqlite3_bind_text(stmt.get(), static_cast<int>(i + 1), bound[i].c_str(), -1,
                          SQLITE_TRANSIENT);
    }

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };

    std::map<std::string, std::set<std::string>> extra_levels = {
        {"kkut_albik", {"klaster"}},
        {"ttkc_barbora", {"kutnohorsko"}},
        {"tneb_kozlik", {"kutnohorsko"}},
        {"tneb_mikes", {"kutnohorsko"}},
        {"tvez_man_8", {"kutnohorsko"}},
        {"ttro_malir", {"kutnohorsko"}},
        {"ttro_bergov", {"kutnohorsko"}},
        {"tzel_david", {"kutnohorsko"}},
        {"tzel_michal", {"kutnohorsko"}},
        {"tsla_nomad", {"kutnohorsko"}},
        {"ksuc_nomad", {"trosecko"}},
    };
    auto collect_soul_levels = [&](const char* tbl) {
        if (sqlite3_table_column_metadata(db.get(), nullptr, tbl, "level",
                                          nullptr, nullptr, nullptr, nullptr, nullptr) != SQLITE_OK) {
            return;
        }
        const std::string q = "SELECT DISTINCT soul_name, level FROM " + std::string(tbl) +
                              " WHERE level IN ('trosecko', 'kutnohorsko', 'klaster')";
        sqlite3_stmt* st = nullptr;
        if (sqlite3_prepare_v2(db.get(), q.c_str(), -1, &st, nullptr) != SQLITE_OK) return;
        while (sqlite3_step(st) == SQLITE_ROW) {
            const unsigned char* s0 = sqlite3_column_text(st, 0);
            const unsigned char* s1 = sqlite3_column_text(st, 1);
            if (s0 && s1) {
                extra_levels[reinterpret_cast<const char*>(s0)].insert(
                    reinterpret_cast<const char*>(s1));
            }
        }
        sqlite3_finalize(st);
    };
    collect_soul_levels("npc_routine_hub");
    collect_soul_levels("npc_routine");

    static const std::set<std::string> kExcludedLocateSouls = {
        "kkut_henry",
        "cutscene_henry_injured_arm",
        "tvez_henrysMother",
        "zachrana_fatherOfHenry",
        "prepadeni_ptacek_naked",
        "hladAZmar_katerina_naked",
        "stealthMiseZaJindru_markvartAulitzMurdered",
        "katuvSleh_hangman",
    };

    std::vector<LocateSoul> out;
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        const std::string soul_name = text(0);
        const std::string full_name = text(1);
        const std::string soul_guid = text(2);
        const std::string region = text(3);
        if (soul_name.empty() || full_name.empty() || soul_guid.empty()) continue;
        if (kExcludedLocateSouls.count(soul_name) != 0) continue;

        std::set<std::string> lvls;
        const std::string primary = level_for_region(region);
        if (!primary.empty()) lvls.insert(primary);
        if (region == "Player party") {
            if (soul_name.rfind("finale_", 0) == 0) {
                lvls.insert("kutnohorsko");
            } else {
                lvls.insert("trosecko");
                lvls.insert("kutnohorsko");
            }
        }
        if (auto it = extra_levels.find(soul_name); it != extra_levels.end()) {
            lvls.insert(it->second.begin(), it->second.end());
        }
        for (const std::string& lvl : lvls) {
            LocateSoul s;
            s.soul_name = soul_name;
            s.full_name = full_name;
            s.soul_guid = soul_guid;
            s.level = lvl;
            out.push_back(std::move(s));
        }
    }
    if (rc != SQLITE_DONE) {
        fail(db.get(), "reading locate souls failed");
    }
    return out;
}

std::vector<std::string> read_story_souls(const std::string& db_path, const Filter& filter) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db(raw_db, &sqlite3_close);

    if (sqlite3_table_column_metadata(db.get(), nullptr, "npc", "is_named",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) != SQLITE_OK) {
        return {};
    }

    const bool has_kind =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "kind",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_fcat =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "faction_category",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_region =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "region",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;

    std::string sql =
        "SELECT n.soul_name "
        "FROM npc n "
        "LEFT JOIN generated_name g USING (soul_id) "
        "WHERE COALESCE(n.is_named, 0) = 1 "
        "AND g.soul_id IS NULL "
        "AND NULLIF(COALESCE(n.soul_id, ''), '') IS NOT NULL "
        "AND LOWER(n.soul_name) NOT LIKE '%dead%' "
        "AND LOWER(n.soul_name) NOT LIKE '%corpse%' ";
    if (has_kind) sql += "AND COALESCE(n.kind, 'human') = 'human' ";
    if (has_fcat) sql += "AND COALESCE(n.faction_category, '') NOT IN ('enemies', 'badGuys', 'death') ";
    if (has_region) sql += "AND COALESCE(n.region, '') NOT IN ('Dead bodies', 'Cutscene', 'Test', 'Player') ";

    std::vector<std::string> bound;
    const struct {
        const char* column;
        const std::vector<std::string>* values;
    } clauses[] = {
        {"n.settlement", &filter.settlements},
        {"n.soul_name", &filter.souls},
    };
    for (const auto& c : clauses) {
        if (c.values->empty()) continue;
        sql += "AND " + std::string(c.column) + " IN (" + placeholders(c.values->size()) + ") ";
        bound.insert(bound.end(), c.values->begin(), c.values->end());
    }
    sql += "ORDER BY n.soul_name";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db.get(), "preparing story souls query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (std::size_t i = 0; i < bound.size(); ++i) {
        sqlite3_bind_text(stmt.get(), static_cast<int>(i + 1), bound[i].c_str(), -1,
                          SQLITE_TRANSIENT);
    }

    static const std::set<std::string> kExcludedStorySouls = {
        "kkut_henry",
        "cutscene_henry_injured_arm",
        "tvez_henrysMother",
        "zachrana_fatherOfHenry",
        "prepadeni_ptacek_naked",
        "hladAZmar_katerina_naked",
        "stealthMiseZaJindru_markvartAulitzMurdered",
        "katuvSleh_hangman",
    };

    std::vector<std::string> out;
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
        if (!p) continue;
        std::string s(reinterpret_cast<const char*>(p));
        if (!s.empty() && kExcludedStorySouls.count(s) == 0 &&
            kcd2_settlements::is_permanent_settlement_soul(s)) {
            out.push_back(std::move(s));
        }
    }
    if (rc != SQLITE_DONE) {
        fail(db.get(), "reading story souls failed");
    }
    return out;
}

std::vector<GuardSoul> read_guard_souls(const std::string& db_path,
                                        const Filter& filter,
                                        const std::vector<Quest>& quests) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db(raw_db, &sqlite3_close);

    if (sqlite3_table_column_metadata(db.get(), nullptr, "npc", "occupation",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) != SQLITE_OK) {
        return {};
    }

    std::set<std::string> excluded = {"tvez_kocour", "kkut_mikulas", "kzik_herold"};
    for (const Quest& q : quests) {
        for (const std::string* s :
             {&q.giver_soul, &q.target_soul, &q.onward_soul, &q.helper_soul, &q.counsel_soul, &q.alt_soul}) {
            if (!s->empty()) excluded.insert(*s);
        }
    }

    struct LevelPt {
        std::string level;
        double x = 0.0;
        double y = 0.0;
    };
    std::map<std::string, std::vector<LevelPt>> coords;
    auto collect = [&](const char* sql) {
        sqlite3_stmt* raw = nullptr;
        if (sqlite3_prepare_v2(db.get(), sql, -1, &raw, nullptr) != SQLITE_OK) return;
        StmtHandle st(raw, &sqlite3_finalize);
        while (sqlite3_step(st.get()) == SQLITE_ROW) {
            const unsigned char* sn = sqlite3_column_text(st.get(), 0);
            const unsigned char* lv = sqlite3_column_text(st.get(), 1);
            if (!sn || !lv) continue;
            coords[reinterpret_cast<const char*>(sn)].push_back(
                {reinterpret_cast<const char*>(lv), sqlite3_column_double(st.get(), 2),
                 sqlite3_column_double(st.get(), 3)});
        }
    };
    collect("SELECT soul_name, level, dump_x, dump_y FROM npc_routine_hub WHERE dump_x IS NOT NULL AND level IS NOT NULL");
    collect("SELECT soul_name, level, pos_x, pos_y FROM npc_routine WHERE pos_x IS NOT NULL AND level IS NOT NULL");
    {
        sqlite3_stmt* raw = nullptr;
        if (sqlite3_prepare_v2(
                db.get(),
                "SELECT m.soul_name, p.level, p.pos FROM social_membership m "
                "JOIN social_place p USING (place_id) WHERE p.pos IS NOT NULL AND p.level IS NOT NULL",
                -1, &raw, nullptr) == SQLITE_OK) {
            StmtHandle st(raw, &sqlite3_finalize);
            while (sqlite3_step(st.get()) == SQLITE_ROW) {
                const unsigned char* sn = sqlite3_column_text(st.get(), 0);
                const unsigned char* lv = sqlite3_column_text(st.get(), 1);
                const unsigned char* ps = sqlite3_column_text(st.get(), 2);
                if (!sn || !lv || !ps) continue;
                double px = 0.0, py = 0.0;
                if (std::sscanf(reinterpret_cast<const char*>(ps), "%lf,%lf", &px, &py) == 2) {
                    coords[reinterpret_cast<const char*>(sn)].push_back(
                        {reinterpret_cast<const char*>(lv), px, py});
                }
            }
        }
    }
    for (std::size_t i = 0; i < kcd2_settlements::kLevelSpawnFallbackCount; ++i) {
        const auto& sp = kcd2_settlements::kLevelSpawnFallbacks[i];
        coords[sp.soul_name].push_back({sp.level, sp.x, sp.y});
    }

    const bool has_skald =
        sqlite3_table_column_metadata(db.get(), nullptr, "skald_character", "skald_character_name",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_kind =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "kind",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_display =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "display_name",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_social_class =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "social_class",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_faction =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "faction_detail",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;
    const bool has_faction_cat =
        sqlite3_table_column_metadata(db.get(), nullptr, "npc", "faction_category",
                                      nullptr, nullptr, nullptr, nullptr, nullptr) == SQLITE_OK;

    std::string name_expr = "g.full_name";
    if (has_skald && has_display) {
        name_expr = "COALESCE(NULLIF(g.full_name, ''), NULLIF(s.full_name, ''), NULLIF(n.display_name, ''), 'Guard')";
    } else if (has_display) {
        name_expr = "COALESCE(NULLIF(g.full_name, ''), NULLIF(n.display_name, ''), 'Guard')";
    } else {
        name_expr = "COALESCE(NULLIF(g.full_name, ''), 'Guard')";
    }

    std::string sql =
        "SELECT n.soul_name, " + name_expr + ", COALESCE(n.gender, 'male') "
        "FROM npc n "
        "LEFT JOIN generated_name g USING (soul_id) ";
    if (has_skald) {
        sql += "LEFT JOIN skald_character s ON s.skald_character_name = n.skald_character_name ";
    }
    sql += "WHERE LOWER(n.soul_name) NOT LIKE '%dead%' "
           "AND LOWER(n.soul_name) NOT LIKE '%corpse%' "
           "AND COALESCE(n.occupation, '') NOT LIKE '%bandit%' ";
    if (has_kind) sql += "AND COALESCE(n.kind, 'human') = 'human' ";
    if (has_faction_cat) sql += "AND COALESCE(n.faction_category, '') != 'enemies' ";
    if (has_social_class) sql += "AND COALESCE(n.social_class, '') NOT IN ('bandit', 'renegade') ";

    sql += "AND (COALESCE(n.occupation, '') IN ('guard', 'guard leader', 'watchman', 'catchpole', 'soldier crime authority') "
           "OR n.soul_name LIKE 'extraGuards_%' ";
    if (has_social_class) {
        sql += "OR COALESCE(n.social_class, '') IN ('guard', 'guardLeader', 'watchman', 'catchpole') ";
    }
    if (has_faction) {
        sql += "OR COALESCE(n.faction_detail, '') = 'soldiers_guards' "
               "OR COALESCE(n.faction_detail, '') LIKE '%militia%Guards%' "
               "OR COALESCE(n.faction_detail, '') LIKE '%townHallGuards%' "
               "OR COALESCE(n.faction_detail, '') = 'commonFolk_vineyard_guards' "
               "OR COALESCE(n.faction_detail, '') = 'commonFolk_monastery_knights' ";
    }
    sql += ") ";

    std::vector<std::string> bound;
    const struct {
        const char* column;
        const std::vector<std::string>* values;
    } clauses[] = {
        {"n.settlement", &filter.settlements},
        {"g.household_key", &filter.households},
        {"n.soul_name", &filter.souls},
    };
    for (const auto& c : clauses) {
        if (c.values->empty()) continue;
        sql += "AND " + std::string(c.column) + " IN (" + placeholders(c.values->size()) + ") ";
        bound.insert(bound.end(), c.values->begin(), c.values->end());
    }
    sql += "ORDER BY n.soul_name";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db.get(), "preparing guard souls query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (std::size_t i = 0; i < bound.size(); ++i) {
        sqlite3_bind_text(stmt.get(), static_cast<int>(i + 1), bound[i].c_str(), -1, SQLITE_TRANSIENT);
    }

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };

    std::vector<GuardSoul> out;
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        const std::string soul = text(0);
        if (soul.empty() || excluded.count(soul) != 0) continue;
        const bool is_dynamic_extra = soul.rfind("extraGuards_", 0) == 0;
        if (!is_dynamic_extra && !kcd2_settlements::is_permanent_settlement_soul(soul)) continue;

        std::string best_pop;
        if (!is_dynamic_extra) {
            const auto it = coords.find(soul);
            if (it == coords.end() || it->second.empty()) continue;
            // Prefer exact Burgher polygon containment; allow up to 60m outside for gate guards.
            double best_d = 60.0;
            for (const LevelPt& pt : it->second) {
                for (std::size_t i = 0; i < kcd2_settlements::kSettlementPolygonCount; ++i) {
                    const auto& poly = kcd2_settlements::kSettlementPolygons[i];
                    if (pt.level != poly.level) continue;
                    const double d = kcd2_settlements::distance_to_polygon(pt.x, pt.y, poly);
                    if (d < best_d || (d == 0.0 && best_pop.empty())) {
                        best_d = d;
                        best_pop = poly.pop_center_id;
                        if (d == 0.0) break;
                    }
                }
                if (best_d == 0.0 && !best_pop.empty()) break;
            }
            if (best_pop.empty()) continue;
        }

        GuardSoul gs;
        gs.soul_name = soul;
        gs.display_name = text(1);
        gs.gender = text(2);
        gs.default_pop_center = std::move(best_pop);
        out.push_back(std::move(gs));
    }
    if (rc != SQLITE_DONE) {
        fail(db.get(), "reading guard souls failed");
    }
    return out;
}

std::vector<Quest> read_quests(const std::string& db_path, const std::vector<Persona>& personas) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db(raw_db, &sqlite3_close);

    // Both tables are the bio generator's, and a database it has not run the quest
    // pass over has neither. That is not an error here: it means no quests.
    for (const char* table : {"npc_quest", "npc_quest_text"}) {
        if (sqlite3_table_column_metadata(db.get(), nullptr, table, "quest_id", nullptr, nullptr,
                                          nullptr, nullptr, nullptr) != SQLITE_OK) {
            return {};
        }
    }

    // Only quests with text: a quest the model has not written yet has no journal
    // entry to show and no card clause to be offered through. The slate is the circle
    // dealer's table and a database from before it has none, so its four columns are
    // read through a left join when the table is there and left at their defaults when
    // it is not.
    const bool slate = sqlite3_table_column_metadata(db.get(), nullptr, "npc_slate", "quest_id",
                                                     nullptr, nullptr, nullptr, nullptr,
                                                     nullptr) == SQLITE_OK;
    // The link columns came later than the slate (quest-design/scenes.md); a slate from
    // before them has no links.
    const bool links = slate && sqlite3_table_column_metadata(db.get(), nullptr, "npc_slate", "after_quest_id",
                                                              nullptr, nullptr, nullptr, nullptr,
                                                              nullptr) == SQLITE_OK;
    // Reward kinds likewise: a slate without them pays as the npc_quest row says.
    const bool rewards = slate && sqlite3_table_column_metadata(db.get(), nullptr, "npc_slate", "reward_kind",
                                                                nullptr, nullptr, nullptr, nullptr,
                                                                nullptr) == SQLITE_OK;
    const std::string sql =
        std::string("SELECT q.quest_id, q.kind, q.giver_soul, q.giver_name, g.soul_id, "
                    "q.target_soul, q.target_name, h.soul_id, q.item_class, q.item_name, "
                    "q.reward_tier, q.reward_groschen, t.name, t.description, t.objective, "
                    "t.log_started, t.log_completed, t.log_giver_dead, q.skill, q.difficulty") +
        (slate ? ", COALESCE(s.chain_id, ''), COALESCE(s.chain_order, 0), "
                 "COALESCE(s.requires_quest_id, ''), COALESCE(s.dispute, 0) "
               : ", '', 0, '', 0 ") +
        ", COALESCE(h.gender, '') " +
        (links ? ", COALESCE(s.after_quest_id, ''), COALESCE(s.after_how, '') " : ", '', '' ") +
        (rewards ? ", COALESCE(s.reward_kind, ''), COALESCE(s.reward_text, '') " : ", '', '' ") +
        ", COALESCE(g.gender, ''), COALESCE(g.region, ''), COALESCE(t.offer, ''), COALESCE(t.thanks, '') " +
        "FROM npc_quest q "
        "JOIN npc_quest_text t USING (quest_id) "
        "JOIN npc g ON g.soul_name = q.giver_soul "
        "LEFT JOIN npc h ON h.soul_name = q.target_soul " +
        (slate ? "LEFT JOIN npc_slate s ON s.quest_id = q.quest_id " : "") +
        "ORDER BY q.quest_id";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db.get(), "preparing quest query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);

    std::set<std::string> renamed;
    for (const Persona& p : personas) renamed.insert(p.soul_name);

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };

    std::vector<Quest> out;
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        Quest q;
        q.id = text(0);
        q.kind = text(1);
        q.giver_soul = text(2);
        q.giver_name = text(3);
        q.giver_guid = text(4);
        q.target_soul = text(5);
        q.target_name = text(6);
        q.target_guid = text(7);
        q.item_class = text(8);
        q.item_name = text(9);
        q.reward_tier = text(10);
        q.reward_groschen = sqlite3_column_int(stmt.get(), 11);
        q.name = text(12);
        q.description = text(13);
        q.objective = text(14);
        q.log_started = text(15);
        q.log_completed = text(16);
        q.log_giver_dead = text(17);
        q.skill = text(18);
        q.difficulty = text(19);
        q.chain_id = text(20);
        q.chain_order = sqlite3_column_int(stmt.get(), 21);
        q.requires_quest_id = text(22);
        q.dispute = sqlite3_column_int(stmt.get(), 23) != 0;
        q.target_gender = text(24);
        q.after_quest_id = text(25);
        q.after_how = text(26);
        q.reward_kind = text(27);
        q.reward_text = text(28);
        q.giver_gender = text(29);
        q.level = level_for_region(text(30));
        q.giver_offer = text(31);
        q.giver_thanks = text(32);
        if (q.id.empty() || q.giver_guid.empty()) continue;
        // A giver on no level has no Level node to be emitted under, so no graph could
        // ever run the errand; the five Trosky givers and the Kuttenberg ones all have one.
        if (q.level.empty()) continue;
        if (!renamed.count(q.giver_soul)) continue;
        // A find, a pray, a leave, a return or a seek has no target at all; every other
        // kind needs a renamed one.
        if (q.is_find() || q.is_pray() || q.is_spot() || q.is_seek()) {
            q.target_soul.clear();
            q.target_name.clear();
            q.target_guid.clear();
        } else if (q.target_guid.empty() || !renamed.count(q.target_soul)) {
            continue;
        }
        // Every seeded quest pays the giver's money, and an errand the giver pays money
        // for has no pay option (he would have paid the holder himself); the generator's
        // npc_quest_lines row, read below, overrides this either way.
        q.pay_groschen = 0;
        out.push_back(std::move(q));
    }
    if (rc != SQLITE_DONE) {
        fail(db.get(), "reading quest rows failed");
    }
    read_holder_lines(db.get(), out);
    read_brawlers(db.get(), out);
    read_clues(db.get(), out);
    read_household(db.get(), out);
    read_onward(db.get(), out, renamed);
    read_helper(db.get(), out, renamed);
    return out;
}

namespace {

void read_helper(sqlite3* db, std::vector<Quest>& quests, const std::set<std::string>& renamed) {
    // The one who can let Henry in (In the Stocks' Elsbeth): by soul_name as the dealer
    // names everybody, resolved to a guid and a gender. They are spoken to through a menu
    // and a marker sits on them, so, like an onward soul, they must be renamed and
    // talkable; a quest whose helper is not is dropped rather than shipped with an
    // optional objective nobody can take up. The holder's household goes with it: the
    // `letin` contexts cover everyone who sleeps under the holder's roof, the helper among
    // them whether or not she sleeps there.
    const char* sql = "SELECT soul_id, COALESCE(gender, '') FROM npc WHERE soul_name = ?";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db, "preparing helper query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (auto it = quests.begin(); it != quests.end();) {
        Quest& q = *it;
        if (q.unyielding && !q.is_retrieve()) {
            throw std::runtime_error("quest " + q.id + " is unyielding but is a " + q.kind +
                                     ", and only a retrieve's holder refuses outright");
        }
        if (!q.chest_pos.empty() && !q.is_retrieve()) {
            throw std::runtime_error("quest " + q.id + " names chest_pos but is a " + q.kind);
        }
        if (!q.is_duel() && !q.fast_travel_to.empty() != (q.fast_travel_at >= 0)) {
            throw std::runtime_error("quest " + q.id + " has one of fast_travel_to and fast_travel_at; the carrying wants both");
        }
        // A duel (npcdb.hpp): the man challenged is giver and target both, the yard is the
        // carry's landing (fast_travel_to, with him set down facing it), and the clock is
        // not wound (no fast_travel_at: he goes now).
        if (q.is_duel()) {
            if (q.target_soul != q.giver_soul) {
                throw std::runtime_error("quest " + q.id + " is a duel whose target is not its giver");
            }
            if (q.fast_travel_to.empty() || q.fast_travel_holder_to.empty()) {
                throw std::runtime_error("quest " + q.id + " is a duel with no fast_travel_to / fast_travel_holder_to");
            }
            if (q.fast_travel_at >= 0) {
                throw std::runtime_error("quest " + q.id + " is a duel with a fast_travel_at; a duel goes now");
            }
            if (q.log_ambushed.empty() || q.log_cowed.empty()) {
                throw std::runtime_error("quest " + q.id + " is a duel with no log_ambushed / log_cowed");
            }
            if (!q.log_target_dead.empty()) {
                throw std::runtime_error("quest " + q.id + " is a duel with a log_target_dead; its death is log_completed_dead");
            }
        }
        if (!q.fast_travel_holder_to.empty() && !q.has_fast_travel()) {
            throw std::runtime_error("quest " + q.id + " has fast_travel_holder_to and no carrying to set him down for");
        }
        // The truth settling at the receiver (npcdb.hpp truth_settles) wants the
        // interrogation, and is the plea's moment answered the other way: not both.
        if (q.truth_settles && !q.has_interrogation()) {
            throw std::runtime_error("quest " + q.id + " has truth_settles and no interrogation for the truth to be told at");
        }
        if (q.truth_settles && q.pleads()) {
            throw std::runtime_error("quest " + q.id + " has truth_settles and a plea (onward_soul); the truth cannot both settle and send back");
        }
        // The turn to the man behind the asking (npcdb.hpp holder_turn): an ask's, written
        // whole or not at all, with the journal's line for the ending.
        if ((!q.holder_turn.empty() || !q.holder_turn_reply.empty() || !q.offer_threat.empty() || !q.offer_threat_reply.empty()) &&
            !q.is_ask()) {
            throw std::runtime_error("quest " + q.id + " has a turn (turn / offer_threat) but is a " + q.kind);
        }
        if (q.is_ask() && (!q.holder_turn.empty() || !q.holder_turn_reply.empty()) && !q.has_turn()) {
            throw std::runtime_error("quest " + q.id + " has a turn half written: turn, turn_reply and log_completed_threatened are all wanted");
        }
        if (q.is_ask() && (!q.offer_threat.empty() || !q.offer_threat_reply.empty()) && !q.has_offer_threat()) {
            throw std::runtime_error("quest " + q.id + " has offer_threat half written: offer_threat, offer_threat_reply and log_completed_threatened are all wanted");
        }
        if (q.is_ask() && (!q.holder_abandon.empty() || !q.holder_abandon_reply.empty()) && !q.has_holder_abandon()) {
            throw std::runtime_error("quest " + q.id + " has the one asked's abandon half written, or written without the turn");
        }
        // An exposure (npcdb.hpp, expose): the witness by soul_name, resolved to a guid --
        // they are never spoken to or marked, so they need not be renamed -- and the
        // household the holder is caught in, which is the witness's, for the welcome that
        // lets Henry stand in it at night. The earlier quest whose Document is the thing
        // must be one of ours, dealt before this one in the same run.
        if (!q.item_of.empty()) {
            if (!q.is_retrieve()) throw std::runtime_error("quest " + q.id + " names item_of but is a " + q.kind);
            const bool known = std::any_of(quests.begin(), quests.end(),
                                           [&](const Quest& o) { return o.id == q.item_of && o.has_dictation(); });
            if (!known) {
                throw std::runtime_error("quest " + q.id + " item_of names " + q.item_of +
                                         ", which is not a dictated letter among the quests read");
            }
        }
        if (!q.holder_enters.empty() && q.seen_with.empty()) {
            throw std::runtime_error("quest " + q.id + " has enters but no seen_with to be seen going in to");
        }
        if (q.any_follow() && q.seen_with.empty()) {
            throw std::runtime_error("quest " + q.id + " has the followed lines but no seen_with to be walking to");
        }
        if (!q.seen_with.empty()) {
            if (!q.is_retrieve()) throw std::runtime_error("quest " + q.id + " names seen_with but is a " + q.kind);
            if (!q.has_expose()) {
                throw std::runtime_error("quest " + q.id + " names seen_with but lacks expose, expose_yes, "
                                         "log_caught or an hour_from/hour_to window");
            }
            if (q.any_follow() && !q.has_follow()) {
                throw std::runtime_error("quest " + q.id + " has some of the followed lines but not all: followed, "
                                         "followed_reply and log_followed");
            }
            if ((!q.holder_follow_warn.empty() || !q.holder_follow_over.empty()) && !q.has_follow()) {
                throw std::runtime_error("quest " + q.id + " has follow_warn or follow_over but no followed street");
            }
            if (q.seen_with == q.giver_soul || q.seen_with == q.target_soul) {
                throw std::runtime_error("quest " + q.id + " names one of its own parties as seen_with");
            }
            if (q.any_bedside() && !q.has_bedside()) {
                throw std::runtime_error("quest " + q.id + " has some of the bedside's lines but not all: wake, "
                                         "wake_reply, denounce, denounce_reply, blackmail, blackmail_yes, "
                                         "blackmail_no, open_denounced, log_denounced, log_completed_denounced, "
                                         "log_completed_exposed_paid and blackmail_groschen");
            }
            // The caught token and the naming token are the quest's one token class.
            if (!q.helper_soul.empty()) {
                throw std::runtime_error("quest " + q.id + " has both a helper and seen_with; one way in per errand");
            }
            if (q.seen_with_name.empty()) q.seen_with_name = q.seen_with;
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, q.seen_with.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " seen_with names " + q.seen_with +
                                         ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading seen_with soul failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            q.seen_with_guid = p ? reinterpret_cast<const char*>(p) : "";
            if (q.seen_with_guid.empty()) {
                throw std::runtime_error("quest " + q.id + " seen_with " + q.seen_with + " has no soul guid");
            }
            q.holder_household_guids = household_of(db, q.seen_with_guid);
            if (q.holder_household_guids.empty()) q.holder_household_guids.push_back(q.seen_with_guid);
            if (std::find(q.holder_household_guids.begin(), q.holder_household_guids.end(), q.target_guid) ==
                q.holder_household_guids.end()) {
                q.holder_household_guids.push_back(q.target_guid);
            }
        }
        // The one with the argument (counsel_soul): a third party, found among the souls,
        // with their menu's two rows and the holder's learned row written.
        if (!q.counsel_soul.empty()) {
            if (!q.has_holder() || q.is_unyielding()) {
                throw std::runtime_error("quest " + q.id + " names counsel_soul but its holder has no menu to be talked round in");
            }
            if (q.counsel_soul == q.giver_soul || q.counsel_soul == q.target_soul) {
                throw std::runtime_error("quest " + q.id + " names one of its own parties as counsel");
            }
            if (q.counsel_ask.empty() || q.counsel_ask_yes.empty() || q.holder_learned.empty() ||
                q.holder_learned_yes.empty()) {
                throw std::runtime_error("quest " + q.id + " names counsel_soul but lacks counsel_ask, "
                                         "counsel_ask_yes, learned or learned_yes");
            }
            if (q.counsel_name.empty()) q.counsel_name = q.counsel_soul;
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, q.counsel_soul.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " counsel_soul names " + q.counsel_soul +
                                         ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading counsel soul failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            q.counsel_guid = p ? reinterpret_cast<const char*>(p) : "";
            p = sqlite3_column_text(stmt.get(), 1);
            q.counsel_gender = p ? reinterpret_cast<const char*>(p) : "";
            if (q.counsel_guid.empty() || !renamed.count(q.counsel_soul)) {
                it = quests.erase(it);
                continue;
            }
        }
        if (!q.alt_soul.empty()) {
            if (!q.has_holder()) {
                throw std::runtime_error("quest " + q.id + " names alt_soul without a holder");
            }
            if (q.alt_soul == q.giver_soul || q.alt_soul == q.target_soul) {
                throw std::runtime_error("quest " + q.id + " names one of its own parties as alt_soul");
            }
            if (q.alt_pay.empty() || q.alt_pay_yes.empty() || q.alt_groschen <= 0) {
                throw std::runtime_error("quest " + q.id + " names alt_soul but lacks alt_pay, alt_pay_yes or alt_groschen");
            }
            if (q.alt_name.empty()) q.alt_name = q.alt_soul;
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, q.alt_soul.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " alt_soul names " + q.alt_soul + ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading alt soul failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            q.alt_guid = p ? reinterpret_cast<const char*>(p) : "";
            p = sqlite3_column_text(stmt.get(), 1);
            q.alt_gender = p ? reinterpret_cast<const char*>(p) : "";
            if (!renamed.count(q.alt_soul)) q.alt_guid.clear();
        }
        if (!q.yara_soul.empty()) {
            if (!q.has_holder()) {
                throw std::runtime_error("quest " + q.id + " names yara_soul without a holder");
            }
            if (q.yara_name.empty()) q.yara_name = "Dicer Yara";
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, q.yara_soul.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " yara_soul names " + q.yara_soul + ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading yara soul failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            q.yara_guid = p ? reinterpret_cast<const char*>(p) : "";
            if (q.yara_guid.empty()) {
                throw std::runtime_error("quest " + q.id + " yara_soul " + q.yara_soul + " has no soul_id");
            }
            // Dicer-debt quests have their own holder menu (no generic dispute broker line).
            q.dispute = false;
        }
        // The disputation (debate_*): all of it or none, on a holder who can be talked round.
        if (q.debate_any()) {
            if (!q.has_holder() || q.is_unyielding()) {
                throw std::runtime_error("quest " + q.id + " has debate rows but its holder has no menu to be argued in");
            }
            if (!q.has_debate()) {
                throw std::runtime_error("quest " + q.id + " has a debate half written: debate_open, learned_yes and, "
                                         "for each of the three stages, objection, sound, sound_cite, sound_no "
                                         "(sound_reply but the last), plausible, plausible_reply, common, common_reply");
            }
        }
        if (q.helper_soul.empty()) { ++it; continue; }
        if (!q.is_unyielding()) {
            throw std::runtime_error("quest " + q.id + " names helper_soul but its holder can be moved; "
                                     "a helper goes with unyielding");
        }
        if (q.helper_soul == q.giver_soul || q.helper_soul == q.target_soul) {
            throw std::runtime_error("quest " + q.id + " names one of its own parties as helper");
        }
        if (!q.has_helper()) {
            throw std::runtime_error("quest " + q.id + " names helper_soul but lacks helper_door, "
                                     "helper_door_yes, helper_door_price, log_named or objective_helper");
        }
        if (!q.helper_key.empty() && !q.has_key()) {
            throw std::runtime_error("quest " + q.id + " has a helper_key row but lacks chest_pos, "
                                     "helper_key_yes, helper_key_no or helper_key_price");
        }
        if (q.helper_name.empty()) q.helper_name = q.helper_soul;
        sqlite3_reset(stmt.get());
        sqlite3_bind_text(stmt.get(), 1, q.helper_soul.c_str(), -1, SQLITE_TRANSIENT);
        const int rc = sqlite3_step(stmt.get());
        if (rc == SQLITE_DONE) {
            throw std::runtime_error("quest " + q.id + " helper_soul names " + q.helper_soul +
                                     ", which npc does not have");
        }
        if (rc != SQLITE_ROW) fail(db, "reading helper soul failed");
        const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
        q.helper_guid = p ? reinterpret_cast<const char*>(p) : "";
        p = sqlite3_column_text(stmt.get(), 1);
        q.helper_gender = p ? reinterpret_cast<const char*>(p) : "";
        if (q.helper_guid.empty() || !renamed.count(q.helper_soul)) {
            it = quests.erase(it);
            continue;
        }
        q.holder_household_guids = household_of(db, q.target_guid);
        if (q.holder_household_guids.empty()) q.holder_household_guids.push_back(q.target_guid);
        if (std::find(q.holder_household_guids.begin(), q.holder_household_guids.end(), q.helper_guid) ==
            q.holder_household_guids.end()) {
            q.holder_household_guids.push_back(q.helper_guid);
        }
        ++it;
    }
    // The references between scenes (npcdb.hpp duel_quest_id, warn_soul, open_on_quest_id,
    // void_if_done_quest_id; bugs.txt 23 Nov 2026), once every quest that will be read is:
    // a reference to a quest not among them is let go -- the door row is the plain refusal
    // again, the link has its one way in, the scene is never voided -- and a reference that
    // names the wrong kind of quest is an error in the data.
    auto known = [&](const std::string& id) -> const Quest* {
        for (const Quest& o : quests) {
            if (o.id == id) return &o;
        }
        return nullptr;
    };
    for (Quest& q : quests) {
        if (!q.duel_quest_id.empty()) {
            if (!q.is_unyielding()) {
                throw std::runtime_error("quest " + q.id + " names duel_quest but its holder can be moved; "
                                         "the duel at the door goes with unyielding");
            }
            if (q.holder_duel_offer.empty() || q.holder_duel_yes.empty() || q.holder_duel_yes_reply.empty() ||
                q.holder_duel_no.empty() || q.holder_duel_no_reply.empty()) {
                throw std::runtime_error("quest " + q.id + " names duel_quest but lacks duel_offer, duel_yes, "
                                         "duel_yes_reply, duel_no or duel_no_reply");
            }
            const Quest* duel = known(q.duel_quest_id);
            if (duel == nullptr) {
                q.duel_quest_id.clear();
            } else if (!duel->is_duel() || duel->giver_soul != q.target_soul) {
                throw std::runtime_error("quest " + q.id + " duel_quest names " + q.duel_quest_id +
                                         ", which is not a duel with this holder as its giver");
            } else if (duel->has_fast_travel()) {
                // The duel's carry rows, for the holder's Talk after the yes (npcdb.hpp door_go).
                q.door_go = duel->fast_travel_row;
                q.door_go_reply = duel->fast_travel_reply;
                q.door_wait = duel->fast_travel_wait_row;
                q.door_wait_reply = duel->fast_travel_wait_reply;
                q.door_later = duel->fast_travel_later_row;
                q.door_later_reply = duel->fast_travel_later_reply;
                q.door_from = duel->fast_travel_from;
                q.door_to = duel->fast_travel_to_hour;
            }
        }
        if (!q.warn_soul.empty()) {
            if (!q.is_deliver()) throw std::runtime_error("quest " + q.id + " names warn_soul but is a " + q.kind);
            if (q.objective_warn.empty()) {
                throw std::runtime_error("quest " + q.id + " names warn_soul but lacks objective_warn");
            }
            if (q.warn_soul == q.giver_soul || q.warn_soul == q.target_soul) {
                throw std::runtime_error("quest " + q.id + " names one of its own parties as warn_soul");
            }
            if (q.warn_name.empty()) q.warn_name = q.warn_soul;
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, q.warn_soul.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " warn_soul names " + q.warn_soul + ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading warn soul failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            q.warn_guid = p ? reinterpret_cast<const char*>(p) : "";
            // Not renamed: nobody to be marked, so no objective (has_warn is false).
            if (!renamed.count(q.warn_soul)) q.warn_guid.clear();
        }
        if (!q.open_on_quest_id.empty()) {
            for (char c : q.open_on_flag) {
                if (!std::isalpha(static_cast<unsigned char>(c))) {
                    throw std::runtime_error("quest " + q.id + " open_on flag '" + q.open_on_flag +
                                             "' is not a store flag's name");
                }
            }
            if (known(q.open_on_quest_id) == nullptr) {
                q.open_on_quest_id.clear();
                q.open_on_flag.clear();
            } else if (!q.is_link()) {
                throw std::runtime_error("quest " + q.id + " has open_on but no after_quest_id for it to be a second way into");
            }
        }
        if (!q.void_if_done_quest_id.empty() && known(q.void_if_done_quest_id) == nullptr) {
            q.void_if_done_quest_id.clear();
        }
    }
}

void read_onward(sqlite3* db, std::vector<Quest>& quests, const std::set<std::string>& renamed) {
    // The one an ask's word is carried on to, by soul_name as the dealer names everybody,
    // resolved to a guid. Unlike a brawler they are spoken to and a marker sits on them, so
    // they must be renamed and talkable the way a giver is; a quest whose onward soul is
    // not is dropped the way one with such a giver is, rather than shipped with a last
    // objective nobody can finish.
    const char* sql = "SELECT soul_id FROM npc WHERE soul_name = ?";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db, "preparing onward query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (auto it = quests.begin(); it != quests.end();) {
        Quest& q = *it;
        if (q.onward_soul.empty()) { ++it; continue; }
        // An ask carries its word on to a third soul; a deliver whose receiver asked how
        // the thing was come by carries a plea back to that receiver (Quest::pleads), and
        // nowhere else.
        if (!q.is_ask() && !q.has_interrogation()) {
            throw std::runtime_error("quest " + q.id + " names onward_soul but is a " + q.kind +
                                     ", and only an ask, or a deliver whose receiver asks, carries its word on");
        }
        if (q.onward_soul == q.giver_soul || (q.is_ask() && q.onward_soul == q.target_soul)) {
            throw std::runtime_error("quest " + q.id + " carries its word on to one of its own parties");
        }
        if (q.is_deliver() && q.onward_soul != q.target_soul) {
            throw std::runtime_error("quest " + q.id + " is a deliver whose plea goes to " + q.onward_soul +
                                     ", not to the receiver " + q.target_soul);
        }
        if (q.log_onward.empty() || q.objective_onward.empty() || q.onward_hand.empty()) {
            throw std::runtime_error("quest " + q.id + " carries its word on but lacks log_onward, "
                                     "objective_onward or onward_hand");
        }
        sqlite3_reset(stmt.get());
        sqlite3_bind_text(stmt.get(), 1, q.onward_soul.c_str(), -1, SQLITE_TRANSIENT);
        const int rc = sqlite3_step(stmt.get());
        if (rc == SQLITE_DONE) {
            throw std::runtime_error("quest " + q.id + " onward_soul names " + q.onward_soul +
                                     ", which npc does not have");
        }
        if (rc != SQLITE_ROW) fail(db, "reading onward soul failed");
        const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
        q.onward_guid = p ? reinterpret_cast<const char*>(p) : "";
        if (q.onward_guid.empty() || !renamed.count(q.onward_soul)) {
            it = quests.erase(it);
            continue;
        }
        ++it;
    }
}

void read_holder_lines(sqlite3* db, std::vector<Quest>& quests) {
    // The holder's lines come from the holder's own generation call and live in their
    // own table, so a database from before the holder spoke has quests and no lines.
    // That is not an error: the mod has a plain line for every slot. The same table
    // carries the journal's log for each way the thing was won and the holder's death,
    // under the names the generator writes them.
    if (quests.empty()) return;
    if (sqlite3_table_column_metadata(db, nullptr, "npc_quest_lines", "quest_id", nullptr,
                                      nullptr, nullptr, nullptr, nullptr) != SQLITE_OK) {
        return;
    }
    const char* sql = "SELECT quest_id, field, text FROM npc_quest_lines";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db, "preparing quest lines query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };
    auto slot = [](Quest& q, const std::string& field) -> std::string* {
        if (field == "open") return &q.holder_open;
        if (field == "refuse") return &q.holder_refuse;
        if (field == "refuse_fop") return &q.holder_refuse_fop;
        if (field == "refuse_soldier") return &q.holder_refuse_soldier;
        if (field == "probe1") return &q.holder_probe1;
        if (field == "probe1_reply") return &q.holder_probe1_reply;
        if (field == "probe2") return &q.holder_probe2;
        if (field == "probe2_reply") return &q.holder_probe2_reply;
        if (field == "probe3") return &q.holder_probe3;
        if (field == "probe3_reply") return &q.holder_probe3_reply;
        if (field == "push_debt") return &q.holder_push_debt;
        if (field == "push_debt_reply") return &q.holder_push_debt_reply;
        if (field == "yara_soul") return &q.yara_soul;
        if (field == "yara_name") return &q.yara_name;
        if (field == "yara_open") return &q.yara_open;
        if (field == "yara_outrage") return &q.yara_outrage;
        if (field == "yara_intimidate") return &q.yara_intimidate;
        if (field == "yara_intimidate_reply") return &q.yara_intimidate_reply;
        if (field == "yara_constance") return &q.yara_constance;
        if (field == "yara_constance_reply") return &q.yara_constance_reply;
        if (field == "yara_play_offer") return &q.yara_play_offer;
        if (field == "yara_play_not_enough") return &q.yara_play_not_enough;
        if (field == "yara_play_not_at_table") return &q.yara_play_not_at_table;
        if (field == "yara_play_start") return &q.yara_play_start;
        if (field == "yara_rematch") return &q.yara_rematch;
        if (field == "yara_leave") return &q.yara_leave;
        if (field == "yara_leave_reply") return &q.yara_leave_reply;
        if (field == "turnin_lie") return &q.giver_turnin_lie;
        if (field == "turnin_lie_reply") return &q.giver_turnin_lie_reply;
        if (field == "turnin_partial_yara") return &q.giver_turnin_partial_yara;
        if (field == "turnin_partial_yara_reply") return &q.giver_turnin_partial_yara_reply;
        if (field == "turnin_won") return &q.giver_turnin_won;
        if (field == "turnin_won_reply") return &q.giver_turnin_won_reply;
        if (field == "turnin_topup") return &q.giver_turnin_topup;
        if (field == "turnin_topup_reply") return &q.giver_turnin_topup_reply;
        if (field == "turnin_topup_yara_reply") return &q.giver_turnin_topup_yara_reply;
        if (field == "spread_ask") return &q.giver_spread_ask;
        if (field == "spread_yes") return &q.giver_spread_yes;
        if (field == "spread_yes_reply") return &q.giver_spread_yes_reply;
        if (field == "spread_no") return &q.giver_spread_no;
        if (field == "spread_no_reply") return &q.giver_spread_no_reply;
        if (field == "log_vincent_debt") return &q.log_vincent_debt;
        if (field == "log_yara_won") return &q.log_yara_won;
        if (field == "log_yara_lost") return &q.log_yara_lost;
        if (field == "log_completed_topup") return &q.log_completed_topup;
        if (field == "persuade") return &q.holder_persuade;
        if (field == "persuade_yes") return &q.holder_persuade_yes;
        if (field == "persuade_no") return &q.holder_persuade_no;
        if (field == "threaten") return &q.holder_threaten;
        if (field == "threaten_yes") return &q.holder_threaten_yes;
        if (field == "threaten_no") return &q.holder_threaten_no;
        if (field == "pay") return &q.holder_pay;
        if (field == "pay_yes") return &q.holder_pay_yes;
        if (field == "leave") return &q.holder_leave;
        if (field == "leave_reply") return &q.holder_leave_reply;
        if (field == "broker") return &q.holder_broker;
        if (field == "broker_reply") return &q.holder_broker_reply;
        if (field == "brokered") return &q.holder_brokered;
        if (field == "brokered_yes") return &q.holder_brokered_yes;
        if (field == "nested") return &q.holder_nested;
        if (field == "nested_yes") return &q.holder_nested_yes;
        if (field == "log_completed_persuaded") return &q.log_completed_persuaded;
        if (field == "log_completed_threatened") return &q.log_completed_threatened;
        if (field == "log_completed_paid") return &q.log_completed_paid;
        if (field == "log_completed_stolen") return &q.log_completed_stolen;
        if (field == "log_completed_brokered") return &q.log_completed_brokered;
        if (field == "log_completed_lied") return &q.log_completed_lied;
        if (field == "log_completed_nested") return &q.log_completed_nested;
        if (field == "log_target_dead") return &q.log_target_dead;
        if (field == "letter") return &q.letter;
        if (field == "hand") return &q.receiver_hand;
        if (field == "hand_reply") return &q.receiver_hand_reply;
        if (field == "hand_read") return &q.receiver_hand_read;
        if (field == "hand_opened") return &q.receiver_hand_opened;
        if (field == "report") return q.is_ask() ? &q.holder_report : &q.giver_report;
        if (field == "keep") return &q.giver_keep;
        if (field == "kept_reply") return &q.giver_kept_reply;
        if (field == "log_completed_kept") return &q.log_completed_kept;
        if (field == "log_opened") return &q.log_opened;
        if (field == "item_kind") return &q.item_kind;
        if (field == "tell_truth") return &q.tell_truth;
        if (field == "tell_truth_reply") return &q.tell_truth_reply;
        if (field == "tell_cover") return &q.tell_cover;
        if (field == "tell_cover_reply") return &q.tell_cover_reply;
        if (field == "tell_named") return &q.tell_named;
        if (field == "tell_named_reply") return &q.tell_named_reply;
        if (field == "tell_heard") return &q.tell_heard;
        if (field == "tell_heard_reply") return &q.tell_heard_reply;
        if (field == "tell_vision") return &q.tell_vision;
        if (field == "tell_vision_reply") return &q.tell_vision_reply;
        if (field == "tell_tale") return &q.tell_tale;
        if (field == "tell_tale_reply") return &q.tell_tale_reply;
        if (field == "log_completed_fibbed") return &q.log_completed_fibbed;
        if (field == "tell_evade") return &q.tell_evade;
        if (field == "tell_evade_yes") return &q.tell_evade_yes;
        if (field == "tell_evade_no") return &q.tell_evade_no;
        if (field == "tell_threat") return &q.tell_threat;
        if (field == "tell_threat_yes") return &q.tell_threat_yes;
        if (field == "tell_threat_no") return &q.tell_threat_no;
        if (field == "tell_late") return &q.tell_late;
        if (field == "tell_late_reply") return &q.tell_late_reply;
        if (field == "tell_hold") return &q.tell_hold;
        if (field == "tell_hold_reply") return &q.tell_hold_reply;
        if (field == "log_completed_pinned") return &q.log_completed_pinned;
        if (field == "log_completed_covered") return &q.log_completed_covered;
        if (field == "log_completed_evaded") return &q.log_completed_evaded;
        if (field == "log_completed_caught") return &q.log_completed_caught;
        if (field == "lie_have") return &q.giver_lie_have;
        if (field == "lie_have_reply") return &q.giver_lie_have_reply;
        if (field == "tell") return &q.giver_tell;
        if (field == "lie") return &q.giver_lie;
        if (field == "quiet") return &q.giver_quiet;
        if (field == "lie_reply") return &q.giver_lie_reply;
        if (field == "quiet_reply") return &q.giver_quiet_reply;
        if (field == "log_seen") return &q.log_seen;
        if (field == "seen_mood") return &q.seen_mood;
        if (field == "log_completed_quiet") return &q.log_completed_quiet;
        if (field == "fought") return &q.giver_fought;
        if (field == "confess") return &q.giver_confess;
        if (field == "fought_reply") return &q.giver_fought_reply;
        if (field == "dead_reply") return &q.giver_dead_reply;
        if (field == "log_beaten") return &q.log_beaten;
        if (field == "log_yielded") return &q.log_yielded;
        if (field == "log_completed_fought") return &q.log_completed_fought;
        if (field == "log_completed_dead") return &q.log_completed_dead;
        if (field == "spot_pos") return &q.spot_pos;
        if (field == "spot_text") return &q.spot_text;
        if (field == "clue_text") return &q.clue_text;
        if (field == "hail") return &q.hail;
        if (field == "dress_target") return &q.dress_target;
        if (field == "dress_giver") return &q.dress_giver;
        if (field == "cost_kept") return &q.cost_kept;
        if (field == "inspect_pos") return &q.inspect_pos;
        if (field == "inspect_pos_2") return &q.inspect_pos_2;
        if (field == "inspect_model") return &q.inspect_model;
        if (field == "inspect_item") return &q.inspect_item;
        if (field == "inspect_aside") return &q.inspect_aside;
        if (field == "inspect_aside_1") return &q.inspect_aside_1;
        if (field == "inspect_aside_2") return &q.inspect_aside_2;
        if (field == "inspect_objective") return &q.inspect_objective;
        if (field == "log_inspected") return &q.log_inspected;
        if (field == "confront") return &q.holder_confront;
        if (field == "confront_yes") return &q.holder_confront_yes;
        if (field == "confront_press") return &q.holder_confront_press;
        if (field == "confront_press_reply") return &q.holder_confront_press_reply;
        if (field == "confront_done") return &q.holder_confront_done;
        if (field == "confront_done_reply") return &q.holder_confront_done_reply;
        if (field == "confront_tell") return &q.holder_confront_tell;
        if (field == "confront_beg") return &q.holder_confront_beg;
        if (field == "confront_bribe") return &q.holder_confront_bribe;
        if (field == "confront_bribe_reply") return &q.holder_confront_bribe_reply;
        if (field == "confront_stand") return &q.holder_confront_stand;
        if (field == "confront_stand_reply") return &q.holder_confront_stand_reply;
        if (field == "confront_pity") return &q.holder_confront_pity;
        if (field == "confront_pity_reply") return &q.holder_confront_pity_reply;
        if (field.rfind("aside:", 0) == 0 && field.size() > 6) return &q.asides[field.substr(6)];
        if (field == "log_completed_secret") return &q.log_completed_secret;
        if (field == "auto_next") return &q.auto_next;
        if (field == "stakeout_pos") return &q.stakeout_pos;
        if (field == "stakeout_dest") return &q.stakeout_dest;
        if (field == "stakeout_cover") return &q.stakeout_cover;
        if (field == "stakeout_chair") return &q.stakeout_chair;
        if (field == "stakeout_door") return &q.stakeout_door;
        if (field == "stakeout_spawn") return &q.stakeout_spawn;
        if (field == "stakeout_ale_pos") return &q.stakeout_ale_pos;
        if (field == "stakeout_chalk_pos") return &q.stakeout_chalk_pos;
        if (field == "stakeout_chalk_aside") return &q.stakeout_chalk_aside;
        if (field == "stakeout_drunk_aside") return &q.stakeout_drunk_aside;
        if (field == "stakeout_aside") return &q.stakeout_aside;
        if (field == "stakeout_objective") return &q.stakeout_objective;
        if (field == "log_denied") return &q.log_denied;
        if (field == "stakeout_warn") return &q.stakeout_warn;
        if (field == "stakeout_spotted") return &q.stakeout_spotted;
        if (field == "stakeout_caught_aside") return &q.stakeout_caught_aside;
        if (field == "stakeout_log_caught") return &q.stakeout_log_caught;
        if (field == "confront_open") return &q.holder_confront_open;
        if (field == "confront_alt") return &q.holder_confront_alt;
        if (field == "confront_silver") return &q.holder_confront_silver;
        if (field == "confront_silver_r2") return &q.holder_confront_silver_r2;
        if (field == "confront_silver_r3") return &q.holder_confront_silver_r3;
        if (field == "confront_silver_reply") return &q.holder_confront_silver_reply;
        if (field == "confront_excuse1") return &q.holder_confront_excuse1;
        if (field == "confront_key_call") return &q.holder_confront_key_call;
        if (field == "confront_excuse2") return &q.holder_confront_excuse2;
        if (field == "confront_sleep_call") return &q.holder_confront_sleep_call;
        if (field == "confront_excuse3") return &q.holder_confront_excuse3;
        if (field == "watch") return &q.holder_watch;
        if (field == "watch_unbroken") return &q.holder_watch_unbroken;
        if (field == "watch_r2") return &q.holder_watch_r2;
        if (field == "watch_r3") return &q.holder_watch_r3;
        if (field == "watch_reply") return &q.holder_watch_reply;
        if (field == "watch_reply_unbroken") return &q.holder_watch_reply_unbroken;
        if (field == "bribe") return &q.holder_bribe;
        if (field == "bribe_reply") return &q.holder_bribe_reply;
        if (field == "report") return &q.holder_report;
        if (field == "report_unbroken") return &q.holder_report_unbroken;
        if (field == "report_reply") return &q.holder_report_reply;
        if (field == "log_rebuffed") return &q.log_rebuffed;
        if (field == "log_abandoned") return &q.log_abandoned;
        if (field == "chest_pos") return &q.chest_pos;
        if (field == "chest_paper") return &q.chest_paper;
        if (field == "chest_paper_read") return &q.chest_paper_read;
        if (field == "chest_paper_name") return &q.chest_paper_name;
        if (field == "helper_soul") return &q.helper_soul;
        if (field == "helper_name") return &q.helper_name;
        if (field == "helper_skill") return &q.helper_skill;
        if (field == "helper_open") return &q.helper_open;
        if (field == "helper_open_reply") return &q.helper_open_reply;
        if (field == "helper_door") return &q.helper_door;
        if (field == "helper_door_yes") return &q.helper_door_yes;
        if (field == "helper_key") return &q.helper_key;
        if (field == "helper_key_yes") return &q.helper_key_yes;
        if (field == "helper_key_no") return &q.helper_key_no;
        if (field == "helper_threat") return &q.helper_threat;
        if (field == "helper_threat_yes") return &q.helper_threat_yes;
        if (field == "helper_threat_no") return &q.helper_threat_no;
        if (field == "helper_leave") return &q.helper_leave;
        if (field == "helper_leave_reply") return &q.helper_leave_reply;
        if (field == "log_named") return &q.log_named;
        if (field == "log_letin") return &q.log_letin;
        if (field == "log_scared") return &q.log_scared;
        if (field == "counsel_soul") return &q.counsel_soul;
        if (field == "counsel_name") return &q.counsel_name;
        if (field == "counsel_open") return &q.counsel_open;
        if (field == "counsel_open_reply") return &q.counsel_open_reply;
        if (field == "counsel_ask") return &q.counsel_ask;
        if (field == "counsel_ask_yes") return &q.counsel_ask_yes;
        if (field == "counsel_leave") return &q.counsel_leave;
        if (field == "counsel_leave_reply") return &q.counsel_leave_reply;
        if (field == "counsel_more") return &q.counsel_more;
        if (field == "counsel_go") return &q.counsel_go;
        if (field == "counsel_go_reply") return &q.counsel_go_reply;
        if (field == "counsel_notes_name") return &q.counsel_notes_name;
        if (field == "counsel_notes") return &q.counsel_notes;
        if (field == "log_counselled") return &q.log_counselled;
        if (field == "objective_counsel") return &q.objective_counsel;
        if (field == "learned") return &q.holder_learned;
        if (field == "learned_yes") return &q.holder_learned_yes;
        // The disputation (npcdb.hpp, DebateStage): debate_open and debate_<k>_<field>.
        if (field == "debate_open") return &q.debate_open;
        if (field.rfind("debate_", 0) == 0 && field.size() > 9 && field[7] >= '1' &&
            field[7] <= char('0' + Quest::kDebateStages) && field[8] == '_') {
            Quest::DebateStage& d = q.debate[field[7] - '1'];
            const std::string part = field.substr(9);
            if (part == "objection") return &d.objection;
            if (part == "sound") return &d.sound;
            if (part == "sound_cite") return &d.sound_cite;
            if (part == "sound_reply") return &d.sound_reply;
            if (part == "sound_no") return &d.sound_no;
            if (part == "plausible") return &d.plausible;
            if (part == "plausible_reply") return &d.plausible_reply;
            if (part == "common") return &d.common;
            if (part == "common_reply") return &d.common_reply;
        }
        if (field == "log_keyed") return &q.log_keyed;
        if (field == "objective_helper") return &q.objective_helper;
        // An exposure (npcdb.hpp, expose): the row, the journal's lines, the earlier quest
        // whose Document is the thing, and the one the holder is caught with.
        if (field == "expose") return &q.holder_expose;
        if (field == "expose_yes") return &q.holder_expose_yes;
        if (field == "log_caught") return &q.log_caught;
        if (field == "log_completed_exposed") return &q.log_completed_exposed;
        // The bedside (npcdb.hpp has_bedside): the waking and the two further rows.
        if (field == "wake") return &q.holder_wake;
        if (field == "wake_reply") return &q.holder_wake_reply;
        if (field == "enters") return &q.holder_enters;
        // The holder turning on Henry in the street (npcdb.hpp has_follow).
        if (field == "followed") return &q.holder_followed;
        if (field == "followed_reply") return &q.holder_followed_reply;
        if (field == "log_followed") return &q.log_followed;
        if (field == "follow_warn") return &q.holder_follow_warn;
        if (field == "follow_over") return &q.holder_follow_over;
        if (field == "denounce") return &q.holder_denounce;
        if (field == "denounce_reply") return &q.holder_denounce_reply;
        if (field == "blackmail") return &q.holder_blackmail;
        if (field == "blackmail_yes") return &q.holder_blackmail_yes;
        if (field == "blackmail_no") return &q.holder_blackmail_no;
        if (field == "open_denounced") return &q.holder_open_denounced;
        if (field == "log_denounced") return &q.log_denounced;
        if (field == "log_completed_denounced") return &q.log_completed_denounced;
        if (field == "log_completed_exposed_paid") return &q.log_completed_exposed_paid;
        if (field == "item_of") return &q.item_of;
        if (field == "seen_with") return &q.seen_with;
        if (field == "seen_with_name") return &q.seen_with_name;
        if (field == "log_prayed") return &q.log_prayed;
        if (field == "cue_sound") return &q.cue_sound;
        if (field == "loot_classes") return &q.loot_classes;
        if (field == "log_left") return &q.log_left;
        if (field == "path") return &q.path;
        if (field == "log_found") return &q.log_found;
        if (field == "spot_lift") return &q.spot_lift;
        if (field == "spotted") return &q.spotted;
        if (field == "discovered") return &q.discovered;
        if (field == "arrived") return &q.arrived;
        if (field == "check") return &q.target_check;
        if (field == "check_reply_1") return &q.target_check_reply[0];
        if (field == "check_reply_2") return &q.target_check_reply[1];
        if (field == "check_reply_3") return &q.target_check_reply[2];
        if (field == "early") return &q.target_early;
        if (field == "early_reply") return &q.target_early_reply;
        if (field == "log_check_1") return &q.log_check[0];
        if (field == "log_check_2") return &q.log_check[1];
        if (field == "log_check_3") return &q.log_check[2];
        if (field == "log_told") return &q.log_told;
        if (field == "gift_classes") return &q.gift_classes;
        if (field == "gift_take") return &q.holder_gift_take;
        if (field == "gift_take_reply") return &q.holder_gift_take_reply;
        if (field == "gift_refuse") return &q.holder_gift_refuse;
        if (field == "gift_refuse_reply") return &q.holder_gift_refuse_reply;
        if (field == "reward_class") return &q.reward_class;
        if (field == "keepsake_class") return &q.keepsake_class;
        if (field == "keepsake_name") return &q.keepsake_name;
        if (field == "thanks_keepsake") return &q.giver_thanks_keepsake;
        if (field == "tell_angry") return &q.giver_tell_angry;
        if (field == "thanks_angry") return &q.giver_thanks_angry;
        if (field == "tell_escaped") return &q.giver_tell_escaped;
        if (field == "thanks_escaped") return &q.giver_thanks_escaped;
        if (field == "tell_secret") return &q.giver_tell_secret;
        if (field == "thanks_secret" || field == "tell_secret_reply") return &q.giver_thanks_secret;
        if (field == "report_unresolved") return &q.giver_report_unresolved;
        if (field == "unresolved_reply") return &q.giver_unresolved_reply;
        if (field == "log_completed_unresolved") return &q.log_completed_unresolved;
        if (field == "alt_soul") return &q.alt_soul;
        if (field == "alt_name") return &q.alt_name;
        if (field == "alt_open") return &q.alt_open;
        if (field == "alt_open_reply") return &q.alt_open_reply;
        if (field == "alt_pay") return &q.alt_pay;
        if (field == "alt_pay_yes") return &q.alt_pay_yes;
        if (field == "alt_leave") return &q.alt_leave;
        if (field == "alt_leave_reply") return &q.alt_leave_reply;
        if (field == "objective_alt") return &q.objective_alt;
        if (field == "log_alt") return &q.log_alt;
        if (field == "log_completed_alt") return &q.log_completed_alt;
        if (field == "told_alt") return &q.giver_told_alt;
        if (field == "told_alt_reply") return &q.giver_told_alt_reply;
        if (field == "onward_soul") return &q.onward_soul;
        if (field == "onward_name") return &q.onward_name;
        if (field == "onward_hand") return &q.onward_hand;
        if (field == "onward_hand_reply") return &q.onward_hand_reply;
        if (field == "onward_hand_read") return &q.onward_hand_read;
        if (field == "log_onward") return &q.log_onward;
        if (field == "objective_onward") return &q.objective_onward;
        if (field == "objective_arranged") return &q.objective_arranged;
        if (field == "log_completed_fallen") return &q.log_completed_fallen;
        if (field == "offer_threat") return &q.offer_threat;
        if (field == "offer_threat_reply") return &q.offer_threat_reply;
        if (field == "turn") return &q.holder_turn;
        if (field == "turn_reply") return &q.holder_turn_reply;
        if (field == "abandon") return &q.holder_abandon;
        if (field == "abandon_reply") return &q.holder_abandon_reply;
        // The duel at the door, the promised warning and the link's second way in
        // (npcdb.hpp duel_quest_id, warn_soul, open_on_quest_id, void_if_done_quest_id);
        // the ids are checked against the quests read once every line is in (read_helper).
        if (field == "duel_quest") return &q.duel_quest_id;
        if (field == "duel_offer") return &q.holder_duel_offer;
        if (field == "duel_yes") return &q.holder_duel_yes;
        if (field == "duel_yes_reply") return &q.holder_duel_yes_reply;
        if (field == "duel_no") return &q.holder_duel_no;
        if (field == "duel_no_reply") return &q.holder_duel_no_reply;
        // The app's carry rows and their answers, kept only for the door the duel is offered
        // at (npcdb.hpp door_go; read_helper copies them onto the holder).
        if (field == "fast_travel") return &q.fast_travel_row;
        if (field == "fast_travel_reply") return &q.fast_travel_reply;
        if (field == "fast_travel_wait") return &q.fast_travel_wait_row;
        if (field == "fast_travel_wait_reply") return &q.fast_travel_wait_reply;
        if (field == "fast_travel_later") return &q.fast_travel_later_row;
        if (field == "fast_travel_later_reply") return &q.fast_travel_later_reply;
        if (field == "warn_soul") return &q.warn_soul;
        if (field == "warn_name") return &q.warn_name;
        if (field == "objective_warn") return &q.objective_warn;
        if (field == "log_warn") return &q.log_warn;
        if (field == "void_if_done") return &q.void_if_done_quest_id;
        // An ambush's, a buy's and a duel's Document pages go where a deliver's letter does:
        // one page per quest, whatever the kind calls it (the duel's is the note on the man).
        if (field == "directions" || field == "charm" || field == "note") return &q.letter;
        if (field == "direct") return &q.target_direct;
        if (field == "direct_reply") return &q.target_direct_reply;
        if (field == "truth") return &q.target_truth;
        if (field == "truth_reply") return &q.target_truth_reply;
        if (field == "log_directed") return &q.log_directed;
        if (field == "log_ambushed") return &q.log_ambushed;
        if (field == "log_cowed") return &q.log_cowed;
        if (field == "taunt") return &q.duel_taunt;
        if (field == "taunt_reply") return &q.duel_taunt_reply;
        if (field == "beg") return &q.duel_beg;
        if (field == "spare") return &q.duel_spare;
        if (field == "spare_reply") return &q.duel_spare_reply;
        if (field == "kill") return &q.duel_kill;
        if (field == "kill_reply") return &q.duel_kill_reply;
        if (field == "carry_class") return &q.carry_class;
        if (field == "carry_name") return &q.carry_name;
        if (field == "routine") return &q.routine;
        if (field == "routine_gone_target") return &q.routine_gone_target;
        if (field == "routine_cowed_target") return &q.routine_cowed_target;
        if (field == "wed_soul") return &q.wed_soul;
        if (field == "wed_name") return &q.wed_name;
        // Giver-side dialogue lines for native Skald quest-giver dialogues (Tier 1 + Tier 2).
        if (field == "opener") return &q.giver_opener;
        if (field == "greet_offer") return &q.giver_greet_offer;
        if (field == "greet_owed") return &q.giver_greet_owed;
        if (field == "greet_handed") return &q.giver_greet_handed;
        if (field == "greet_rebuffed") return &q.giver_greet_rebuffed;
        if (field == "greet_rebuffed_ask") return &q.giver_greet_rebuffed_ask;
        if (field == "rebuffed_row") return &q.giver_rebuffed_row;
        if (field == "named_row") return &q.giver_named_row;
        if (field == "named_reply") return &q.giver_named_reply;
        if (field == "named_more") return &q.giver_named_more;
        if (field == "named_more_reply") return &q.giver_named_more_reply;
        if (field == "named_more_2") return &q.giver_named_more_2;
        if (field == "named_more_2_reply") return &q.giver_named_more_2_reply;
        if (field == "named_more_3") return &q.giver_named_more_3;
        if (field == "named_more_3_reply") return &q.giver_named_more_3_reply;
        if (field == "more") return &q.giver_more;
        if (field == "more_reply") return &q.giver_more_reply;
        if (field == "more_2") return &q.giver_more_2;
        if (field == "more_2_reply") return &q.giver_more_2_reply;
        if (field == "more_3") return &q.giver_more_3;
        if (field == "more_3_reply") return &q.giver_more_3_reply;
        if (field == "refuse_lie") return &q.giver_refuse_lie;
        if (field == "refuse_lie_reply") return &q.giver_refuse_lie_reply;
        if (field == "accept") return &q.giver_accept;
        if (field == "agreed") return &q.giver_agreed;
        if (field == "offer_2") return &q.giver_offer_2;
        if (field == "accept_warn") return &q.giver_accept_warn;
        if (field == "accept_warn_reply") return &q.giver_accept_warn_reply;
        if (field == "offer_no") return &q.giver_offer_no;
        if (field == "offer_no_reply") return &q.giver_offer_no_reply;
        if (field == "decline_row") return &q.giver_decline_row;
        if (field == "decline_reply") return &q.giver_decline_reply;
        if (field == "thanks_rough") return &q.giver_thanks_rough;
        if (field == "thanks_onward") return &q.giver_thanks_onward;
        if (field == "apologise") return &q.giver_apologise;
        if (field == "apologise_yes") return &q.giver_apologise_yes;
        if (field == "apologise_no") return &q.giver_apologise_no;
        if (field == "pry") return &q.giver_pry;
        if (field == "pry_yes") return &q.giver_pry_yes;
        if (field == "pry_no") return &q.giver_pry_no;
        if (field == "pry_press") return &q.giver_pry_press;
        if (field == "pry_press_no") return &q.giver_pry_press_no;
        if (field == "opinion_ask" || field == "opinion") return &q.giver_opinion_ask;
        if (field == "opinion_1") return &q.giver_opinion_rows[0];
        if (field == "opinion_2") return &q.giver_opinion_rows[1];
        if (field == "opinion_3") return &q.giver_opinion_rows[2];
        if (field == "opinion_1_reply") return &q.giver_opinion_replies[0];
        if (field == "opinion_2_reply") return &q.giver_opinion_replies[1];
        if (field == "opinion_3_reply") return &q.giver_opinion_replies[2];
        if (field == "paper_ask") return &q.giver_paper_ask;
        if (field == "paper_reply") return &q.giver_paper_reply;
        if (field == "told") return &q.giver_told;
        if (field == "told_reply") return &q.giver_told_reply;
        if (field == "lie_soft") return &q.giver_lie_soft;
        if (field == "lie_soft_reply") return &q.giver_lie_soft_reply;
        if (field == "lie_big") return &q.giver_lie_big;
        if (field == "lie_big_reply") return &q.giver_lie_big_reply;
        if (field == "told_cursed") return &q.giver_told_cursed;
        if (field == "told_reply_cursed") return &q.giver_told_reply_cursed;
        if (field == "told_mocked") return &q.giver_told_mocked;
        if (field == "told_reply_mocked") return &q.giver_told_reply_mocked;
        if (field == "give") return &q.giver_give;
        if (field == "give_exposed") return &q.giver_give_exposed;
        if (field == "thanks_exposed") return &q.giver_thanks_exposed;
        if (field == "told_denounced") return &q.giver_told_denounced;
        if (field == "told_reply_denounced") return &q.giver_told_reply_denounced;
        if (field == "denounced_reply") return &q.giver_denounced_reply;
        if (field == "fallen") return &q.giver_fallen;
        if (field == "fallen_reply") return &q.giver_fallen_reply;
        if (field == "give_up_reply") return &q.giver_give_up_reply;
        if (field == "routine_wed_target") return &q.routine_wed_target;
        if (field == "routine_wed_soul") return &q.routine_wed_soul;
        if (field == "dress_wed") return &q.dress_wed;
        // A dictated letter's lines (npcdb.hpp, dictate): the parts said, the giver's
        // dictation prompts/replies, the page pieces by outcome, the receiver's remarks by
        // outcome, his verdicts and the journal's lines.
        if (field == "dictate_begin") return &q.dictate_begin;
        if (field == "dictate_done") return &q.dictate_done;
        if (field == "dictate") return &q.dictate_resume;
        if (field == "greet_unwritten") return &q.giver_greet_unwritten;
        if (field == "letter_open") return &q.letter_open;
        if (field == "letter_close") return &q.letter_close;
        if (field == "verdict_prayer") return &q.verdict_prayer;
        if (field == "verdict_cursed") return &q.verdict_cursed;
        if (field == "verdict_mocked") return &q.verdict_mocked;
        if (field == "log_written") return &q.log_written;
        if (field == "log_completed_cursed") return &q.log_completed_cursed;
        if (field == "log_completed_mocked") return &q.log_completed_mocked;
        for (int k = 0; k < Quest::kDictationParts; ++k) {
            const std::string n = std::to_string(k + 1);
            if (field == "dictate_" + n) return &q.dictate[k];
            if (field == "write_" + n) return &q.dictate_choice[k][0];
            if (field == "write_" + n + "_reply") return &q.dictate_choice_reply[k][0];
            if (field == "reconsider_" + n) return &q.reconsider_row[k];
            if (field == "reconsider_" + n + "_reply") return &q.dictate_choice_reply[k][1];
            if (field == "soften_" + n) return &q.dictate_choice[k][2];
            if (field == "soften_" + n + "_reply") return &q.dictate_choice_reply[k][2];
            if (field == "embellish_" + n) return &q.dictate_choice[k][3];
            if (field == "embellish_" + n + "_reply") return &q.dictate_choice_reply[k][3];
            if (field == "letter_" + n) return &q.letter_part[k][0];
            if (field == "letter_" + n + "_soft") return &q.letter_part[k][2];
            if (field == "letter_" + n + "_over") return &q.letter_part[k][3];
            if (field == "read_" + n) return &q.read_part[k][0];
            if (field == "read_" + n + "_soft") return &q.read_part[k][2];
            if (field == "read_" + n + "_over") return &q.read_part[k][3];
        }
        return nullptr;
    };

    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        const std::string id = text(0), field = text(1), words = text(2);
        for (Quest& q : quests) {
            if (q.id != id) continue;
            if (field == "pay_groschen") {
                // The generator's figure, whatever it is: 0 means the giver is paying
                // money, so Henry may not buy the thing off the holder (the giver
                // would have done that himself and kept Henry out of it), and the
                // menu shows no pay option at all.
                q.pay_groschen = std::atoi(words.c_str());
            } else if (field == "purse_groschen") {
                // A duel's man's purse at the carry (DuelKit); anything under one is none.
                q.purse_groschen = std::max(0, std::atoi(words.c_str()));
            } else if (field == "count") {
                // A find's number of the thing, a mind's of visits, a return's of the goods;
                // anything under one is the one.
                q.count = std::max(1, std::atoi(words.c_str()));
            } else if (field == "min_health") {
                // A find's least freshness, on 0..1; a figure over 1 is read as a percent.
                double h = std::atof(words.c_str());
                if (h > 1.0) h /= 100.0;
                q.min_health = (h < 0.0 || h > 1.0) ? 0.0 : h;
            } else if (field == "hour_from" || field == "hour_to") {
                // A leave's window, in game hours; blank or out of range is any hour.
                const int hour = std::atoi(words.c_str());
                (field == "hour_from" ? q.hour_from : q.hour_to) =
                    (words.empty() || hour < 0 || hour > 23) ? -1 : hour;
            } else if (field == "hail_hours") {
                // The giver's day, `H-H` in game hours; anything else is any hour.
                int from = -1, to = -1;
                if (std::sscanf(words.c_str(), "%d-%d", &from, &to) == 2 && from >= 0 && from <= 23 && to >= 0 &&
                    to <= 23 && from != to) {
                    q.hail_hour_from = from;
                    q.hail_hour_to = to;
                } else if (!words.empty()) {
                    throw std::runtime_error("quest " + q.id + " hail_hours wants H-H in game hours, got '" + words + "'");
                }
            } else if (field == "routine_bed_target") {
                // The scheduler override's bed, `Class/name@x,y`: the spot is the watch's
                // anchor for the door and the street (has_bed_spot). The class is the
                // scheduler script's business; a line with no spot anchors nothing.
                double x = 0, y = 0;
                const std::size_t at = words.find('@');
                if (at != std::string::npos && std::sscanf(words.c_str() + at + 1, "%lf,%lf", &x, &y) == 2) {
                    q.bed_x = x;
                    q.bed_y = y;
                }
            } else if (field == "fast_travel_to") {
                // The carrying's landing spot, "x,y,z" (has_fast_travel).
                double x = 0, y = 0, z = 0;
                if (std::sscanf(words.c_str(), "%lf,%lf,%lf", &x, &y, &z) != 3) {
                    throw std::runtime_error("quest " + q.id + " fast_travel_to wants x,y,z, got '" + words + "'");
                }
                q.fast_travel_to = words;
            } else if (field == "fast_travel_holder_to") {
                // Where the holder is set down as Henry lands, "x,y,z" (npcdb.hpp).
                double x = 0, y = 0, z = 0;
                if (std::sscanf(words.c_str(), "%lf,%lf,%lf", &x, &y, &z) != 3) {
                    throw std::runtime_error("quest " + q.id + " fast_travel_holder_to wants x,y,z, got '" + words + "'");
                }
                q.fast_travel_holder_to = words;
            } else if (field == "fast_travel_at") {
                // The hour the clock is wound on to, "hh:mm" of the day.
                int hh = -1, mm = 0;
                if (std::sscanf(words.c_str(), "%d:%d", &hh, &mm) < 1 || hh < 0 || hh > 23 || mm < 0 || mm > 59) {
                    throw std::runtime_error("quest " + q.id + " fast_travel_at wants hh:mm, got '" + words + "'");
                }
                q.fast_travel_at = hh + mm / 60.0;
            } else if (field == "routine_home_at") {
                // The holder's homecoming, "hh:mm": the scheduler script's spec, and the
                // hour the street night's marker comes on (has_follow). Anything else is
                // the script's to complain about; the marker falls back to the watch's start.
                int hh = -1, mm = 0;
                if (std::sscanf(words.c_str(), "%d:%d", &hh, &mm) >= 1 && hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
                    q.home_at = hh + mm / 60.0;
                }
            } else if (field == "fast_travel_hours") {
                // The hours Henry can ask the carrying in, "from-to" of the day: the app's
                // for laying the row, and the mod's for the wait (npcdb.hpp fast_travel_from:
                // a duel's carry asked before dark winds the clock on to the window's start).
                double from = 0, to = 0;
                if (std::sscanf(words.c_str(), "%lf-%lf", &from, &to) == 2 && from < to) {
                    q.fast_travel_from = from;
                    q.fast_travel_to_hour = to;
                }
            } else if (field == "blackmail_groschen") {
                // The bedside's price for Henry's silence, over the thing itself.
                q.blackmail_groschen = std::max(0, std::atoi(words.c_str()));
            } else if (field == "bribe_groschen") {
                q.bribe_groschen = std::max(0, std::atoi(words.c_str()));
            } else if (field == "reward_count") {
                q.reward_count = std::max(1, std::atoi(words.c_str()));
            } else if (field == "alt_groschen") {
                q.alt_groschen = std::max(0, std::atoi(words.c_str()));
            } else if (field == "strip_weapons_giver") {
                q.strip_weapons_giver = words == "1" || words == "yes" || words == "true";
            } else if (field == "strip_weapons_target") {
                q.strip_weapons_target = words == "1" || words == "yes" || words == "true";
            } else if (field == "stakeout_hour") {
                double h = -1.0;
                if (std::sscanf(words.c_str(), "%lf", &h) == 1 && h >= 0.0 && h < 24.0) {
                    q.stakeout_hour = h;
                }
            } else if (field == "welcome") {
                // The giver's house open to Henry from accept on, which every quest has
                // unless this says a plain no (read_household resolves who lives there).
                q.welcome = !(words == "0" || words == "no" || words == "false");
            } else if (field == "truth_settles") {
                // The interrogation's truth settles the errand at the receiver (npcdb.hpp).
                q.truth_settles = words == "1" || words == "yes" || words == "true";
            } else if (field == "unyielding") {
                // A holder who cannot be moved: the menu's rows are refusals (In the Stocks).
                q.unyielding = words == "1" || words == "yes" || words == "true";
            } else if (field == "open_on") {
                // The link's second way in, "<quest id> <flag>" (npcdb.hpp open_on_quest_id).
                char other[64] = {}, flag[64] = {};
                if (std::sscanf(words.c_str(), "%63s %63s", other, flag) != 2) {
                    throw std::runtime_error("quest " + q.id + " open_on wants '<quest id> <flag>', got '" + words + "'");
                }
                q.open_on_quest_id = other;
                q.open_on_flag = flag;
            } else if (field == "chest_lock") {
                // The chest's lock difficulty on the engine's 0..1; blank or out of range is
                // the very hard one the sacristan boasts of.
                const double d = std::atof(words.c_str());
                q.chest_lock = (words.empty() || d <= 0.0 || d > 1.0) ? 0.9 : d;
            } else if (field == "helper_door_price" || field == "helper_key_price") {
                // What the helper asks, in groschen; nothing under one is no row.
                (field == "helper_door_price" ? q.helper_door_price : q.helper_key_price) =
                    std::max(0, std::atoi(words.c_str()));
            } else if (field == "curse_parts") {
                // The parts the receiver will not carry as said, 1-based.
                std::string part;
                for (char c : words + " ") {
                    if (c >= '0' && c <= '9') {
                        part += c;
                        continue;
                    }
                    if (!part.empty()) {
                        const int n = std::atoi(part.c_str());
                        if (n >= 1 && n <= Quest::kDictationParts) q.curse_parts.push_back(n);
                    }
                    part.clear();
                }
            } else if (field == "brawl_with") {
                // A travel's brawlers, by soul_name, however the generator ran them
                // together; resolved to guids once every quest is read (read_brawlers).
                std::string name;
                for (char c : words + " ") {
                    if (c == ' ' || c == ',' || c == '\t' || c == '\n' || c == ';') {
                        if (!name.empty()) q.brawl_souls.push_back(name);
                        name.clear();
                    } else {
                        name += c;
                    }
                }
            } else if (field == "routine_day") {
                q.routine_day = words;
                const std::size_t first_at = words.find('@');
                const std::size_t last_at = words.rfind('@');
                double rx = 0.0, ry = 0.0;
                // Only off-site churchyard shrine scenes (`praying`, e.g. Holy Jest / A Beggar's Heart)
                // gate quest offerability on a 22m `giverSpot` radius; home-side `sweeping` / `Bench` /
                // `leaningSpot` `@x,y` hints must stay offerable when Kuttenberg rain sends NPCs ~35-50m under shelter!
                if (first_at != std::string::npos && last_at != first_at &&
                    words.find("praying") != std::string::npos &&
                    std::sscanf(words.c_str() + last_at + 1, "%lf,%lf", &rx, &ry) == 2) {
                    q.routine_day_x = rx;
                    q.routine_day_y = ry;
                    q.has_routine_day_spot = true;
                }
            } else if (std::string* where = slot(q, field)) {
                *where = words;
            }
        }
    }
    if (rc != SQLITE_DONE) {
        fail(db, "reading quest lines failed");
    }
}

void read_brawlers(sqlite3* db, std::vector<Quest>& quests) {
    // The brawlers are named the way the dealer names everybody, by soul_name, and the graph
    // wants soul_ids. They need not be renamed or talkable -- nobody speaks to them and no
    // marker sits on them -- but they must exist: a name the npc table has not would be a
    // fight with nobody in it, and nothing in the game would say why.
    const char* sql = "SELECT soul_id FROM npc WHERE soul_name = ?";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db, "preparing brawler query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (Quest& q : quests) {
        if (q.brawl_souls.empty()) continue;
        if (!q.is_travel() && !q.is_ambush() && !q.is_duel()) {
            throw std::runtime_error("quest " + q.id + " names brawl_with but is a " + q.kind +
                                     ", and only a travel, an ambush or a duel stages a brawl");
        }
        for (const std::string& name : q.brawl_souls) {
            // The one looked at is the other side of the fight, not a member of this one.
            if (name == q.target_soul) continue;
            sqlite3_reset(stmt.get());
            sqlite3_bind_text(stmt.get(), 1, name.c_str(), -1, SQLITE_TRANSIENT);
            const int rc = sqlite3_step(stmt.get());
            if (rc == SQLITE_DONE) {
                throw std::runtime_error("quest " + q.id + " brawl_with names " + name +
                                         ", which npc does not have");
            }
            if (rc != SQLITE_ROW) fail(db, "reading brawler failed");
            const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
            const std::string guid = p ? reinterpret_cast<const char*>(p) : "";
            if (guid.empty()) {
                throw std::runtime_error("quest " + q.id + " brawl_with names " + name +
                                         ", who has no soul_id");
            }
            if (std::find(q.brawl_guids.begin(), q.brawl_guids.end(), guid) == q.brawl_guids.end()) {
                q.brawl_guids.push_back(guid);
            }
        }
        if (q.brawl_guids.empty()) {
            throw std::runtime_error("quest " + q.id + " brawl_with names nobody but the target");
        }
        if (q.is_travel() && q.log_seen.empty()) {
            // The brawl hangs off the arrival trigger, which is only emitted when there is
            // a journal line for the arrival; a fight the journal cannot mention is one the
            // quest has no way to start.
            throw std::runtime_error("quest " + q.id + " names brawl_with but has no log_seen");
        }
        if (q.is_ambush() && q.log_ambushed.empty()) {
            // The same for an ambush: its fight hangs off the token's trigger, emitted only
            // with the journal line for it.
            throw std::runtime_error("quest " + q.id + " names brawl_with but has no log_ambushed");
        }
    }
    for (const Quest& q : quests) {
        if (q.is_ambush() && q.brawl_guids.empty()) {
            throw std::runtime_error("quest " + q.id + " is an ambush with nobody in brawl_with");
        }
        if (q.is_duel() && q.brawl_guids.empty()) {
            throw std::runtime_error("quest " + q.id + " is a duel with nobody in brawl_with to come at Henry's back");
        }
        if (q.is_ambush() && q.spot_pos.empty()) {
            throw std::runtime_error("quest " + q.id + " is an ambush with no spot_pos");
        }
        if (q.is_seek() && q.spot_pos.empty()) {
            throw std::runtime_error("quest " + q.id + " is a seek with no spot_pos");
        }
        if (q.is_buy() && q.carry_class.empty()) {
            throw std::runtime_error("quest " + q.id + " is a buy with no carry_class");
        }
        if (q.is_buy() && q.pay_groschen <= 0) {
            throw std::runtime_error("quest " + q.id + " is a buy with no pay_groschen");
        }
        if (!q.keepsake_class.empty() && !q.is_find()) {
            throw std::runtime_error("quest " + q.id + " has a keepsake and is not a find");
        }
        if (!q.keepsake_class.empty() && q.spot_pos.empty()) {
            throw std::runtime_error("quest " + q.id + " has a keepsake and no spot_pos to lay it at");
        }
    }
    for (Quest& q : quests) {
        // A dictated letter: the parts are all or nothing, since the app's menu, the
        // Documents and the receiver's reading each count on every one; the curse is the
        // last part unless the lines say otherwise.
        bool any = !q.letter_open.empty() || !q.letter_close.empty();
        for (int k = 0; k < Quest::kDictationParts; ++k) any = any || !q.dictate[k].empty() || !q.letter_part[k][0].empty();
        if (any && !q.has_dictation()) {
            throw std::runtime_error("quest " + q.id + " has some of a dictation's lines but not all of "
                                     "dictate_1..3, letter_1..3, letter_open, letter_close and the three verdicts");
        }
        if (q.has_dictation() && q.curse_parts.empty()) q.curse_parts.push_back(Quest::kDictationParts);
    }
}

void read_clues(sqlite3* db, std::vector<Quest>& quests) {
    // Who knows where a seek's animal went, when the giver does not (Quest::clues): the
    // souls with a topic that is a clue for the quest (npc_knowledge.clue_quest, set by
    // hand in the refined layer), one each, in soul_name order so the objectives are stable
    // from run to run. A database from before the column (9 Nov 2026) or without the
    // tables (the fixtures) has no clues to give, and the seek keeps its giver's marker.
    // clue_blank (Clue::blank) is newer still; without the column every holder's answer
    // counts.
    const bool has_blank = sqlite3_table_column_metadata(db, nullptr, "npc_knowledge", "clue_blank", nullptr, nullptr,
                                                         nullptr, nullptr, nullptr) == SQLITE_OK;
    const std::string blank = has_blank ? "MAX(COALESCE(k.clue_blank, 0))" : "0";
    const std::string sql =
        "SELECT k.soul_name, n.soul_id, COALESCE(g.full_name, ''), " + blank + ", "
        "COALESCE(n.gender, ''), MAX(COALESCE(k.label, '')), MAX(COALESCE(k.text, '')) "
        "FROM npc_knowledge k "
        "JOIN npc n USING (soul_name) LEFT JOIN generated_name g ON g.soul_id = n.soul_id "
        "WHERE k.clue_quest = ?1 AND n.soul_id IS NOT NULL "
        "GROUP BY k.soul_name ORDER BY k.soul_name";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) return;
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (Quest& q : quests) {
        if (!q.is_seek() || !q.spot_text.empty()) continue;
        sqlite3_reset(stmt.get());
        sqlite3_bind_text(stmt.get(), 1, q.id.c_str(), -1, SQLITE_TRANSIENT);
        int rc;
        while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
            auto text = [&](int col) {
                const unsigned char* p = sqlite3_column_text(stmt.get(), col);
                return std::string(p ? reinterpret_cast<const char*>(p) : "");
            };
            Quest::Clue clue{text(0), text(2), text(1), text(4), text(5), text(6)};
            clue.blank = sqlite3_column_int(stmt.get(), 3) != 0;
            if (clue.guid.empty() || clue.guid == q.giver_guid) continue;
            if (clue.name.empty()) clue.name = clue.soul;
            q.clues.push_back(std::move(clue));
        }
        if (rc != SQLITE_DONE) fail(db, "reading a seek's clue-holders failed");
    }
}

std::vector<std::string> household_of(sqlite3* db, const std::string& guid) {
    // Who sleeps under a soul's roof: the routine dump (npc_routine) has a sleeping slot
    // per soul with the bed's position, and a house's beds stand within a few metres of
    // one another -- Joan's eight housemates all sleep at 2593.9, 2642.6 and the farm's two
    // catchpoles five metres off in the next room. The hub guid is no use for this: it is
    // one per soul (2915 distinct of 2921). The soul first, then the rest by name, so the
    // emitted asset is stable from run to run. A dormitory is not a household: a soul among
    // forty sleepers in a lodging house has none, and the list is the soul alone.
    const char* sql =
        "SELECT DISTINCT n.soul_id FROM npc_routine r JOIN npc n ON n.soul_name = r.soul_name "
        "WHERE r.activity_family = 'sleeping' AND r.level = ("
        "  SELECT g.level FROM npc_routine g JOIN npc gn ON gn.soul_name = g.soul_name "
        "  WHERE gn.soul_id = ?1 AND g.activity_family = 'sleeping' LIMIT 1) "
        "AND EXISTS (SELECT 1 FROM npc_routine g JOIN npc gn ON gn.soul_name = g.soul_name "
        "  WHERE gn.soul_id = ?1 AND g.activity_family = 'sleeping' AND g.level = r.level "
        "  AND abs(g.pos_x - r.pos_x) <= ?2 AND abs(g.pos_y - r.pos_y) <= ?2) "
        "AND n.soul_id <> ?1 ORDER BY r.soul_name";
    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &raw_stmt, nullptr) != SQLITE_OK) {
        fail(db, "preparing household query failed");
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    std::vector<std::string> out;
    out.push_back(guid);
    sqlite3_bind_text(stmt.get(), 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt.get(), 2, Quest::kHouseholdMetres);
    int rc;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), 0);
        if (p != nullptr && *p != '\0') out.emplace_back(reinterpret_cast<const char*>(p));
    }
    if (rc != SQLITE_DONE) fail(db, "reading household failed");
    if (out.size() > Quest::kHouseholdMost) out.clear();
    return out;
}

void read_household(sqlite3* db, std::vector<Quest>& quests) {
    // The giver's household, for the welcome: a giver who sleeps in a dormitory opens
    // nobody's door (household_of gives nobody, and the welcome is off).
    for (Quest& q : quests) {
        if (!q.welcome) continue;
        q.welcome_guids = household_of(db, q.giver_guid);
        if (q.welcome_guids.empty()) q.welcome = false;
    }
}

}  // namespace

std::vector<std::string> Quest::counsel_parts() const {
    // The answer cut at its blank lines (a line of nothing but spaces counts), each part
    // trimmed; an answer written in one breath is one part, and the talk is as it was.
    std::vector<std::string> parts;
    std::string part;
    auto flush = [&]() {
        const std::size_t a = part.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) {
            part.clear();
            return;
        }
        const std::size_t b = part.find_last_not_of(" \t\r\n");
        parts.push_back(part.substr(a, b - a + 1));
        part.clear();
    };
    std::size_t i = 0;
    while (i < counsel_ask_yes.size()) {
        if (counsel_ask_yes[i] == '\n') {
            // A blank line: the newline, then only spaces up to another newline.
            std::size_t j = i + 1;
            while (j < counsel_ask_yes.size() && (counsel_ask_yes[j] == ' ' || counsel_ask_yes[j] == '\t' ||
                                                  counsel_ask_yes[j] == '\r')) {
                ++j;
            }
            if (j < counsel_ask_yes.size() && counsel_ask_yes[j] == '\n') {
                flush();
                i = j + 1;
                continue;
            }
            part += ' ';
            ++i;
            continue;
        }
        part += counsel_ask_yes[i];
        ++i;
    }
    flush();
    if (parts.empty()) parts.push_back(counsel_ask_yes);
    return parts;
}

std::vector<std::string> Quest::dictation_variants() const {
    // Every combination of the parts' outcomes, first part slowest, so "000" comes first
    // and the order is the same on every build (the item table and the Lua are read
    // against each other by digit string, not by position).
    std::vector<std::string> out;
    if (!has_dictation()) return out;
    out.emplace_back("");
    for (int k = 0; k < kDictationParts; ++k) {
        std::vector<std::string> next;
        for (const std::string& head : out) {
            for (int outcome : dictation_outcomes(k)) next.push_back(head + static_cast<char>('0' + outcome));
        }
        out = std::move(next);
    }
    return out;
}

std::string Quest::dictated_letter(const std::string& wrote) const {
    // The open, then each part as chosen on its own line (a part left out leaves no gap),
    // then the close after a blank line; the parts run on as one paragraph, as the plain
    // `letter` has them.
    std::string body;
    for (int k = 0; k < kDictationParts && k < static_cast<int>(wrote.size()); ++k) {
        const int outcome = wrote[k] - '0';
        if (outcome < 0 || outcome > 3 || outcome == 1) continue;
        const std::string& part = letter_part[k][outcome];
        if (part.empty()) continue;
        if (!body.empty()) body += " ";
        body += part;
    }
    std::string page = letter_open;
    if (!body.empty()) page += " " + body;
    return page + "\n\n" + letter_close;
}

std::vector<std::string> Quest::resolutions() const {
    // Only the ways this errand can actually end. A pay log with no pay option, or a
    // brokered log on a quest with no dispute, would be a port nothing ever fires and a
    // journal line nobody reads; the generator leaves those blank, and blanks are skipped
    // here either way.
    std::vector<std::string> out;
    if (is_find()) return out;   // brought is the plain completion, and the only one
    if (is_travel() || is_spot() || is_seek()) {
        // Told as it was is the plain completion; the lie and the silence have their own.
        // (A leave's and a return's rows at the giver's are the travel's; a seek's are
        // the tell and the quiet, with no lie, so its generator writes no lied log.)
        if (!is_seek() && !log_completed_lied.empty()) out.emplace_back("lied");
        if (!log_completed_quiet.empty()) out.emplace_back("quiet");
        return out;
    }
    if (is_deliver()) {
        // Delivered is the plain completion; the letter's other two endings have their
        // own logs, and the ports are dealt only when the generator wrote them.
        if (!log_completed_kept.empty()) out.emplace_back("kept");
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        // A pleading deliver's third answer (npcdb.hpp kResolutions): Henry will go and
        // threaten the man himself rather than beg for him.
        if (pleads() && !log_completed_threatened.empty()) out.emplace_back("threatened");
        // The interrogation's five other endings, only when the receiver asks (the rows
        // are written) and the journal has the line.
        if (has_interrogation()) {
            if (!log_completed_pinned.empty()) out.emplace_back("pinned");
            if (!log_completed_covered.empty()) out.emplace_back("covered");
            if (!log_completed_fibbed.empty()) out.emplace_back("fibbed");
            if (!log_completed_evaded.empty()) out.emplace_back("evaded");
            if (!log_completed_caught.empty()) out.emplace_back("caught");
        }
        // A dictated letter's two verdicts beside the prayer taken, when the journal has them.
        if (has_dictation()) {
            if (!log_completed_cursed.empty()) out.emplace_back("cursed");
            if (!log_completed_mocked.empty()) out.emplace_back("mocked");
        }
        return out;
    }
    if (is_beat()) {
        // The amends agreed is the plain completion, with a log per way of getting there
        // as a retrieve has; the fight, the lie and the death have their own.
        if (!log_completed_persuaded.empty()) out.emplace_back("persuaded");
        if (!log_completed_threatened.empty()) out.emplace_back("threatened");
        if (!log_completed_paid.empty() && pay_groschen > 0) out.emplace_back("paid");
        if (!log_completed_fought.empty()) out.emplace_back("fought");
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        if (!log_completed_dead.empty()) out.emplace_back("dead");
        if (!log_completed_unresolved.empty()) out.emplace_back("unresolved");
        if (has_alt() && !log_completed_alt.empty()) out.emplace_back("alt");
        return out;
    }
    if (is_pray()) {
        // Knelt and said is the plain completion; said without going has its own.
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        return out;
    }
    if (is_mind()) {
        // The count done and told is the plain completion; told before the count, and the
        // target dead before it, have their own.
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        if (!log_completed_dead.empty()) out.emplace_back("dead");
        return out;
    }
    if (is_duel()) {
        // Spared is the plain completion; killed in it has its own (the man's death, which
        // ends the duel where it is, in the fight or off the begging's menu).
        if (!log_completed_dead.empty()) out.emplace_back("dead");
        return out;
    }
    if (is_ask() || is_ambush()) {
        // The truth carried back is the plain completion, however it was got out of the
        // one asked; the lie, the silence and the death have their own. (An ambush's truth
        // is the way the frightened drinker gives up.)
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        if (!log_completed_quiet.empty()) out.emplace_back("quiet");
        if (!log_completed_secret.empty()) out.emplace_back("secret");
        if (!log_completed_dead.empty()) out.emplace_back("dead");
        // The one asked fallen before the morning's meeting (has_fall).
        if (has_fall()) out.emplace_back("fallen");
        // Henry turned from the asking to the man behind it (has_turn, has_offer_threat).
        if (is_ask() && (has_turn() || has_offer_threat())) out.emplace_back("threatened");
        if (!log_completed_unresolved.empty()) out.emplace_back("unresolved");
        if (has_alt() && !log_completed_alt.empty()) out.emplace_back("alt");
        return out;
    }
    if (is_buy()) {
        // The charm bought and brought is the plain completion; the price overstated has
        // its own, and so has the charm got off the holder some other way.
        if (!log_completed_paid.empty() && pay_groschen > 0) out.emplace_back("paid");
        if (!holder_threaten.empty() && !holder_threaten_yes.empty() && !log_completed_threatened.empty()) {
            out.emplace_back("threatened");
        }
        if (!log_completed_stolen.empty()) out.emplace_back("stolen");
        if (!log_completed_lied.empty()) out.emplace_back("lied");
        return out;
    }
    const struct {
        const char* how;
        const std::string* log;
        bool possible;
    } ways[] = {
        {"persuaded", &log_completed_persuaded, true},
        {"threatened", &log_completed_threatened, true},
        {"paid", &log_completed_paid, pay_groschen > 0},
        {"stolen", &log_completed_stolen, true},
        {"brokered", &log_completed_brokered, dispute},
        // The lie a dispute's broker row can be, or the lie told with the thing in Henry's
        // coat where the giver wrote the row for it (lie_have).
        {"lied", &log_completed_lied, dispute || !giver_lie_have.empty()},
        {"nested", &log_completed_nested, !requires_quest_id.empty()},
        // The holder caught where he should not be, and the thing given up for silence.
        {"exposed", &log_completed_exposed, has_expose()},
        // The bedside's two more (npcdb.hpp has_bedside).
        {"exposed_paid", &log_completed_exposed_paid, has_bedside()},
        {"denounced", &log_completed_denounced, has_bedside()},
        {"unresolved", &log_completed_unresolved, true},
        {"alt", &log_completed_alt, has_alt()},
    };
    for (const auto& way : ways) {
        if (way.possible && !way.log->empty()) out.emplace_back(way.how);
    }
    return out;
}

namespace {

// The stories a new game has on, by the title of any of their scenes (the first is as good
// as the last: the whole story comes with it). Everything else the database deals is off
// until the player asks for it, which keeps the mod's own errands to the ones that have been
// played through and are worth the trouble.
const char* const kQuestsOnByDefault[] = {
    "Forget Me Not",
    "Plump as a Friar",
    "In the Stocks",
    "Holy Jest",
    "Words Must Not Fail",
    "A Beggar's Heart",
    "A Bump in the Night",
    "Hard Nut to Crack",
    "Charity Begins at Home",
    "The Beggar's Secret",
    "Words at the Well",
    "Reap What You Sow",
};

std::string lowered(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

}  // namespace

std::vector<std::size_t> story_of(const std::vector<Quest>& quests, std::size_t at) {
    // Links both ways: a scene to the one before it, and a chain's link to the one under it.
    std::vector<std::vector<std::size_t>> next(quests.size());
    auto join = [&](std::size_t a, std::size_t b) {
        next[a].push_back(b);
        next[b].push_back(a);
    };
    for (std::size_t i = 0; i < quests.size(); ++i) {
        for (std::size_t j = 0; j < quests.size(); ++j) {
            if (i == j) continue;
            if (!quests[i].after_quest_id.empty() && quests[i].after_quest_id == quests[j].id) join(i, j);
            if (!quests[i].chain_id.empty() && quests[i].chain_id == quests[j].chain_id &&
                quests[i].chain_order == quests[j].chain_order + 1) {
                join(i, j);
            }
        }
    }
    std::vector<bool> seen(quests.size(), false);
    std::vector<std::size_t> out{at};
    seen[at] = true;
    for (std::size_t k = 0; k < out.size(); ++k) {
        for (std::size_t n : next[out[k]]) {
            if (seen[n]) continue;
            seen[n] = true;
            out.push_back(n);
        }
    }
    std::sort(out.begin(), out.end());
    return out;
}

void apply_quest_defaults(std::vector<Quest>& quests, bool all_on) {
    for (Quest& q : quests) q.off_by_default = !all_on;
    if (all_on) return;
    for (const char* title : kQuestsOnByDefault) {
        bool found = false;
        for (std::size_t i = 0; i < quests.size(); ++i) {
            if (lowered(quests[i].name) != lowered(title)) continue;
            found = true;
            for (std::size_t j : story_of(quests, i)) quests[j].off_by_default = false;
        }
        // Said, not fatal: a database cut down to a few souls has not lost the quest. But a
        // renamed one would otherwise turn its story off without a word.
        if (!found && !quests.empty()) {
            std::fprintf(stderr, "kcd2modgen: warning: \"%s\" is on by default and no quest read is called that\n",
                         title);
        }
    }
}

std::vector<QaNpc> read_qa_npcs(const std::string& db_path,
                                const std::vector<Persona>& personas) {
    sqlite3* db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        if (db) sqlite3_close(db);
        return {};
    }
    struct Guard {
        sqlite3* db;
        ~Guard() { sqlite3_close(db); }
    } guard{db};

    std::unordered_map<std::string, const Persona*> by_soul;
    for (const Persona& p : personas) by_soul[p.soul_name] = &p;

    const char* sql =
        "SELECT p.soul_name, COALESCE(gn.full_name, ''), COALESCE(n.gender, 'male'), COALESCE(n.region, ''),"
        "  (SELECT words FROM npc_default_greeting g WHERE g.soul_name=p.soul_name AND g.met=0 LIMIT 1),"
        "  (SELECT words FROM npc_default_greeting g WHERE g.soul_name=p.soul_name AND g.met=1 LIMIT 1),"
        "  (SELECT text FROM npc_seed_answer s WHERE s.soul_name=p.soul_name AND s.intent='about' AND s.variant=0 LIMIT 1),"
        "  (SELECT text FROM npc_seed_answer s WHERE s.soul_name=p.soul_name AND s.intent='help' AND s.variant=0 LIMIT 1),"
        "  COALESCE(n.social_class, '')"
        " FROM npc_person p"
        " JOIN npc n ON n.soul_name=p.soul_name"
        " LEFT JOIN generated_name gn ON gn.soul_id=n.soul_id";

    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return {};

    std::map<std::string, QaNpc> found;
    while (sqlite3_step(st) == SQLITE_ROW) {
        auto col = [&](int i) -> std::string {
            const unsigned char* t = sqlite3_column_text(st, i);
            return t ? reinterpret_cast<const char*>(t) : std::string();
        };
        const std::string soul = col(0);
        if (soul.empty() || by_soul.find(soul) == by_soul.end()) continue;
        if (found.find(soul) != found.end()) continue;

        const std::string level = level_for_region(col(3));
        if (level.empty()) continue;  // skip "Dead bodies" / non-level NPCs

        QaNpc q;
        q.soul_name = soul;
        q.full_name = col(1).empty() ? by_soul[soul]->full_name : col(1);
        q.gender = col(2);
        q.level = level;
        q.greet_first = col(4);
        q.greet_repeat = col(5);
        if (q.greet_repeat.empty()) q.greet_repeat = q.greet_first;
        q.about = col(6);
        q.help = col(7);
        const std::string scls = col(8);
        q.is_beggar = (scls == "beggar" || scls == "refugee");
        if (q.greet_first.empty() || (q.about.empty() && q.help.empty())) continue;
        found[soul] = std::move(q);
    }
    sqlite3_finalize(st);

    // Optional standalone Q&A favor & pair tables (skipped cleanly if absent in older DBs).
    auto table_exists = [&](const char* name) -> bool {
        sqlite3_stmt* chk = nullptr;
        bool ok = false;
        if (sqlite3_prepare_v2(db, "SELECT 1 FROM sqlite_master WHERE type='table' AND name=?", -1, &chk, nullptr) ==
            SQLITE_OK) {
            sqlite3_bind_text(chk, 1, name, -1, SQLITE_STATIC);
            ok = (sqlite3_step(chk) == SQLITE_ROW);
        }
        if (chk) sqlite3_finalize(chk);
        return ok;
    };

    if (table_exists("npc_qa_favor")) {
        bool has_task_message = false;
        {
            sqlite3_stmt* pst = nullptr;
            if (sqlite3_prepare_v2(db, "PRAGMA table_info(npc_qa_favor)", -1, &pst, nullptr) == SQLITE_OK) {
                while (sqlite3_step(pst) == SQLITE_ROW) {
                    const unsigned char* cname = sqlite3_column_text(pst, 1);
                    if (cname && std::string(reinterpret_cast<const char*>(cname)) == "task_message") {
                        has_task_message = true;
                    }
                }
                sqlite3_finalize(pst);
            }
        }
        const std::string fsql =
            std::string("SELECT soul_name, flat_refusal, min_charisma, COALESCE(flat_refusal_line,''),"
            "  COALESCE(charisma_refusal,''), COALESCE(bypass_line,''), COALESCE(refusal_pitch,''),"
            "  COALESCE(accept_prompt,''), COALESCE(accept_reply,''), COALESCE(decline_prompt,''),"
            "  COALESCE(reminder_line,''), COALESCE(complete_prompt,''), COALESCE(complete_reply,''),"
            "  COALESCE(task_kind,''), COALESCE(task_groschen,0), COALESCE(task_item_class,''),"
            "  COALESCE(task_item_count,1), COALESCE(task_item_name,''), COALESCE(task_target_soul,''),"
            "  COALESCE(task_pos,''), COALESCE(task_label,''), COALESCE(task_skill,''),"
            "  COALESCE(task_difficulty,'Medium'), COALESCE(task_diag_prompt,''),"
            "  COALESCE(task_diag_yes,''), COALESCE(task_diag_no,''), COALESCE(task_consequence,''),"
            "  COALESCE(kin_souls,''), ") +
            (has_task_message ? "COALESCE(task_message,'')" : "''") +
            " FROM npc_qa_favor";
        sqlite3_stmt* fst = nullptr;
        if (sqlite3_prepare_v2(db, fsql.c_str(), -1, &fst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(fst) == SQLITE_ROW) {
                auto fcol = [&](int i) -> std::string {
                    const unsigned char* t = sqlite3_column_text(fst, i);
                    return t ? reinterpret_cast<const char*>(t) : std::string();
                };
                const std::string soul = fcol(0);
                auto it = found.find(soul);
                if (it == found.end()) continue;
                QaFavor& f = it->second.favor;
                f.present = true;
                f.flat_refusal = sqlite3_column_int(fst, 1) != 0;
                f.min_charisma = sqlite3_column_int(fst, 2);
                f.flat_refusal_line = fcol(3);
                f.charisma_refusal = fcol(4);
                f.bypass_line = fcol(5);
                f.refusal_pitch = fcol(6);
                f.accept_prompt = fcol(7);
                f.accept_reply = fcol(8);
                f.decline_prompt = fcol(9);
                f.reminder_line = fcol(10);
                f.complete_prompt = fcol(11);
                f.complete_reply = fcol(12);
                f.task_kind = fcol(13);
                f.task_groschen = sqlite3_column_int(fst, 14);
                f.task_item_class = fcol(15);
                f.task_item_count = sqlite3_column_int(fst, 16);
                if (f.task_item_count < 1) f.task_item_count = 1;
                f.task_item_name = fcol(17);
                f.task_target_soul = fcol(18);
                f.task_pos = fcol(19);
                f.task_label = fcol(20);
                f.task_skill = fcol(21);
                f.task_difficulty = fcol(22);
                f.task_diag_prompt = fcol(23);
                f.task_diag_yes = fcol(24);
                f.task_diag_no = fcol(25);
                f.task_consequence = fcol(26);
                f.kin_souls = fcol(27);
                f.task_message = fcol(28);
            }
            sqlite3_finalize(fst);
        }
    }

    if (table_exists("npc_qa_letter")) {
        const char* lsql =
            "SELECT soul_name, stage, COALESCE(npc_line,''), COALESCE(lit_prompt,''),"
            "  COALESCE(imp_prompt,''), COALESCE(dec_prompt,''), COALESCE(dec_spoken,'')"
            " FROM npc_qa_letter ORDER BY soul_name, stage";
        sqlite3_stmt* lst = nullptr;
        if (sqlite3_prepare_v2(db, lsql, -1, &lst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(lst) == SQLITE_ROW) {
                auto lcol = [&](int i) -> std::string {
                    const unsigned char* t = sqlite3_column_text(lst, i);
                    return t ? reinterpret_cast<const char*>(t) : std::string();
                };
                auto it = found.find(lcol(0));
                if (it == found.end()) continue;
                QaFavor::LetterStage st;
                st.npc_line = lcol(2);
                st.lit_prompt = lcol(3);
                st.imp_prompt = lcol(4);
                st.dec_prompt = lcol(5);
                st.dec_spoken = lcol(6);
                if (!st.npc_line.empty() && !st.lit_prompt.empty() && !st.imp_prompt.empty() &&
                    !st.dec_prompt.empty() && !st.dec_spoken.empty()) {
                    it->second.favor.letter_stages.push_back(std::move(st));
                }
            }
            sqlite3_finalize(lst);
        }
    }

    if (table_exists("npc_qa_pair")) {
        const char* psql =
            "SELECT soul_name, slot, COALESCE(category,''), COALESCE(question,''), COALESCE(answer,''),"
            "  COALESCE(quest_id,''), COALESCE(marker_soul,''), COALESCE(marker_pos,''), COALESCE(marker_label,'')"
            " FROM npc_qa_pair ORDER BY soul_name, slot";
        sqlite3_stmt* pst = nullptr;
        if (sqlite3_prepare_v2(db, psql, -1, &pst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(pst) == SQLITE_ROW) {
                auto pcol = [&](int i) -> std::string {
                    const unsigned char* t = sqlite3_column_text(pst, i);
                    return t ? reinterpret_cast<const char*>(t) : std::string();
                };
                const std::string soul = pcol(0);
                auto it = found.find(soul);
                if (it == found.end()) continue;
                int slot = sqlite3_column_int(pst, 1);
                if (slot < 1 || slot > 4) continue;
                QaPair pr;
                pr.slot = slot;
                pr.category = pcol(2);
                pr.question = pcol(3);
                pr.answer = pcol(4);
                pr.quest_id = pcol(5);
                pr.marker_soul = pcol(6);
                pr.marker_pos = pcol(7);
                pr.marker_label = pcol(8);
                if (pr.question.empty() || pr.answer.empty()) continue;
                it->second.pairs.push_back(std::move(pr));
            }
            sqlite3_finalize(pst);
        }
    }

    if (table_exists("npc_qa_tip")) {
        const char* tsql =
            "SELECT soul_name, is_tipster, COALESCE(tip_kind,''), COALESCE(question,''), COALESCE(answer,''),"
            "  COALESCE(marker_soul,''), COALESCE(marker_pos,''), COALESCE(marker_label,''), COALESCE(quest_id,''),"
            "  COALESCE(ref_soul,''), COALESCE(ref_name,''), COALESCE(dir_prompt,''), COALESCE(dir_reply,'')"
            " FROM npc_qa_tip";
        sqlite3_stmt* tst = nullptr;
        if (sqlite3_prepare_v2(db, tsql, -1, &tst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(tst) == SQLITE_ROW) {
                auto tcol = [&](int i) -> std::string {
                    const unsigned char* t = sqlite3_column_text(tst, i);
                    return t ? reinterpret_cast<const char*>(t) : std::string();
                };
                auto it = found.find(tcol(0));
                if (it == found.end()) continue;
                QaTip& tp = it->second.tip;
                tp.is_tipster = sqlite3_column_int(tst, 1) != 0;
                tp.tip_kind = tcol(2);
                tp.question = tcol(3);
                tp.answer = tcol(4);
                tp.marker_soul = tcol(5);
                tp.marker_pos = tcol(6);
                tp.marker_label = tcol(7);
                tp.quest_id = tcol(8);
                tp.ref_soul = tcol(9);
                tp.ref_name = tcol(10);
                tp.dir_prompt = tcol(11);
                tp.dir_reply = tcol(12);
                tp.present = !tp.question.empty() && !tp.answer.empty();
            }
            sqlite3_finalize(tst);
        }
    }

    std::vector<QaNpc> out;
    out.reserve(found.size());
    int next_id = 1;
    for (auto& kv : found) {
        kv.second.id = next_id++;
        out.push_back(std::move(kv.second));
    }
    return out;
}

std::vector<DanceSoul> read_dance_souls(const std::string& db_path,
                                        const Filter& filter,
                                        const std::vector<Persona>& personas) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db_holder(raw_db, &sqlite3_close);
    sqlite3* db = db_holder.get();

    auto col_exists = [&](const char* tbl, const char* col) {
        return sqlite3_table_column_metadata(db, nullptr, tbl, col, nullptr, nullptr, nullptr,
                                             nullptr, nullptr) == SQLITE_OK;
    };
    if (!col_exists("npc", "soul_name")) return {};

    std::set<std::string> persona_souls;
    for (const auto& p : personas) persona_souls.insert(p.soul_name);

    static const std::set<std::string> kVipDanceSouls = {
        "ttro_katerina",
        "tkop_ptacek",
        "kkut_rozaRuthard",
        "tneb_klara",
        "tsem_woman_2",
        "tsla_woman_2",
    };
    static const std::set<std::string> kHostileClasses = {
        "bandit",       "banditLeader", "cuman",    "cumanLeader", "renegade",
        "ruffian",      "prisoner",     "player",   "animal-tamed","animal-wild",
        "dogCompanion", "dog_aggressive", "dog_home", "wolf",
    };

    std::map<std::string, std::string> spouses;
    if (col_exists("npc_relationship", "soul_name") &&
        col_exists("npc_relationship", "other_soul_name") &&
        col_exists("npc_relationship", "relationship")) {
        const char* rsql =
            "SELECT soul_name, other_soul_name FROM npc_relationship "
            "WHERE relationship IN ('husband', 'wife') AND other_soul_name <> '' "
            "ORDER BY soul_name, other_soul_name";
        sqlite3_stmt* rst = nullptr;
        if (sqlite3_prepare_v2(db, rsql, -1, &rst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(rst) == SQLITE_ROW) {
                const unsigned char* s0 = sqlite3_column_text(rst, 0);
                const unsigned char* s1 = sqlite3_column_text(rst, 1);
                if (s0 && s1) {
                    spouses.emplace(reinterpret_cast<const char*>(s0),
                                    reinterpret_cast<const char*>(s1));
                }
            }
            sqlite3_finalize(rst);
        }
    }

    const bool has_kind = col_exists("npc", "kind");
    const bool has_named = col_exists("npc", "is_named");
    const bool has_class = col_exists("npc", "social_class");
    const bool has_occ = col_exists("npc", "occupation");
    const bool has_gender = col_exists("npc", "gender");
    const bool has_skald = col_exists("npc", "skald_character_name") &&
                           col_exists("skald_character", "skald_character_name") &&
                           col_exists("skald_character", "age_label");

    std::string sql = "SELECT n.soul_name, ";
    sql += has_gender ? "COALESCE(n.gender, ''), " : "'', ";
    sql += has_class ? "COALESCE(n.social_class, ''), " : "'', ";
    sql += has_occ ? "COALESCE(n.occupation, ''), " : "'', ";
    sql += has_skald ? "COALESCE(sc.age_label, ''), " : "'', ";
    sql += has_named ? "COALESCE(n.is_named, 0) " : "0 ";
    sql += "FROM npc n ";
    if (has_skald) {
        sql += "LEFT JOIN skald_character sc ON sc.skald_character_name = n.skald_character_name ";
    }
    std::string where_prefix = "WHERE ";
    if (has_kind) {
        sql += "WHERE COALESCE(n.kind, 'human') = 'human' ";
        where_prefix = "AND ";
    }
    std::vector<std::string> bound;
    if (!filter.settlements.empty() && col_exists("npc", "settlement")) {
        sql += where_prefix + "n.settlement IN (" + placeholders(filter.settlements.size()) + ") ";
        where_prefix = "AND ";
        bound.insert(bound.end(), filter.settlements.begin(), filter.settlements.end());
    }
    if (!filter.souls.empty()) {
        sql += where_prefix + "n.soul_name IN (" + placeholders(filter.souls.size()) + ") ";
        where_prefix = "AND ";
        bound.insert(bound.end(), filter.souls.begin(), filter.souls.end());
    }
    sql += "ORDER BY n.soul_name";

    sqlite3_stmt* raw_stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &raw_stmt, nullptr) != SQLITE_OK) {
        return {};
    }
    StmtHandle stmt(raw_stmt, &sqlite3_finalize);
    for (std::size_t i = 0; i < bound.size(); ++i) {
        sqlite3_bind_text(stmt.get(), static_cast<int>(i + 1), bound[i].c_str(), -1,
                          SQLITE_TRANSIENT);
    }

    auto text = [&](int col) {
        const unsigned char* p = sqlite3_column_text(stmt.get(), col);
        return p ? std::string(reinterpret_cast<const char*>(p)) : std::string();
    };

    std::vector<DanceSoul> out;
    while (sqlite3_step(stmt.get()) == SQLITE_ROW) {
        const std::string soul = text(0);
        if (soul.empty()) continue;
        if (soul == "kkut_henry" || soul.rfind("cutscene_", 0) == 0 ||
            soul.find("Murdered") != std::string::npos || soul.find("_naked") != std::string::npos) {
            continue;
        }
        const std::string gender = text(1);
        const std::string sclass = text(2);
        const std::string occ = text(3);
        const std::string age = text(4);
        const bool is_named = sqlite3_column_int(stmt.get(), 5) != 0;

        if (!sclass.empty() && sclass.rfind("horse_", 0) == 0) continue;
        if (kHostileClasses.count(sclass) != 0) continue;

        const bool in_persona = persona_souls.count(soul) != 0;
        const bool is_vip = kVipDanceSouls.count(soul) != 0;
        if (!in_persona && !is_named && !is_vip) continue;

        DanceSoul ds;
        ds.soul_name = soul;
        ds.gender = gender;
        ds.social_class = sclass;
        ds.occupation = occ;
        ds.age = (age == "unspecified") ? "" : age;
        auto sit = spouses.find(soul);
        if (sit != spouses.end()) ds.spouse_soul = sit->second;
        ds.silent_vanilla = (!in_persona && !is_vip && is_named);
        out.push_back(std::move(ds));
    }
    return out;
}

std::vector<std::pair<std::string, std::string>> read_ui_prompts(const std::string& db_path,
                                                                 const std::string& modid) {
    sqlite3* raw_db = nullptr;
    if (sqlite3_open_v2(db_path.c_str(), &raw_db, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        DbHandle doomed(raw_db, &sqlite3_close);
        throw std::runtime_error("cannot open " + db_path + ": " +
                                 (raw_db ? sqlite3_errmsg(raw_db) : "out of memory"));
    }
    DbHandle db_holder(raw_db, &sqlite3_close);
    sqlite3* db = db_holder.get();

    auto col_exists = [&](const char* tbl, const char* col) {
        return sqlite3_table_column_metadata(db, nullptr, tbl, col, nullptr, nullptr, nullptr,
                                             nullptr, nullptr) == SQLITE_OK;
    };

    std::map<std::string, std::string> by_key;
    const std::string default_prefix = "moonshine_names_";

    if (col_exists("npc_ui_prompt", "string_key") && col_exists("npc_ui_prompt", "prompt_text")) {
        const char* sql =
            "SELECT string_key, prompt_text FROM npc_ui_prompt "
            "WHERE prompt_text <> '' ORDER BY string_key";
        sqlite3_stmt* st = nullptr;
        if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) == SQLITE_OK) {
            while (sqlite3_step(st) == SQLITE_ROW) {
                const unsigned char* k0 = sqlite3_column_text(st, 0);
                const unsigned char* t0 = sqlite3_column_text(st, 1);
                if (!k0 || !t0) continue;
                std::string k(reinterpret_cast<const char*>(k0));
                std::string t(reinterpret_cast<const char*>(t0));
                if (k.empty() || t.empty()) continue;
                if (k.rfind(default_prefix, 0) == 0 && modid != "moonshine_names") {
                    k = modid + "_" + k.substr(default_prefix.size());
                }
                by_key[std::move(k)] = std::move(t);
            }
            sqlite3_finalize(st);
        }
    }

    if (col_exists("npc_quest_lines", "quest_id") && col_exists("npc_quest_lines", "field") &&
        col_exists("npc_quest_lines", "text")) {
        const char* qsql =
            "SELECT quest_id, field, text FROM npc_quest_lines "
            "WHERE field LIKE 'ui:%' AND text <> '' ORDER BY quest_id, field";
        sqlite3_stmt* qst = nullptr;
        if (sqlite3_prepare_v2(db, qsql, -1, &qst, nullptr) == SQLITE_OK) {
            while (sqlite3_step(qst) == SQLITE_ROW) {
                const unsigned char* q0 = sqlite3_column_text(qst, 0);
                const unsigned char* f0 = sqlite3_column_text(qst, 1);
                const unsigned char* t0 = sqlite3_column_text(qst, 2);
                if (!q0 || !f0 || !t0) continue;
                const std::string qid(reinterpret_cast<const char*>(q0));
                const std::string fld(reinterpret_cast<const char*>(f0));
                std::string txt(reinterpret_cast<const char*>(t0));
                if (qid.empty() || fld.rfind("ui:", 0) != 0 || fld.size() <= 3 || txt.empty()) {
                    continue;
                }
                by_key[modid + "_q_" + qid + "_" + fld.substr(3)] = std::move(txt);
            }
            sqlite3_finalize(qst);
        }
    }

    std::vector<std::pair<std::string, std::string>> out;
    out.reserve(by_key.size());
    for (auto& kv : by_key) {
        out.emplace_back(kv.first, std::move(kv.second));
    }
    return out;
}

}  // namespace kcd2
