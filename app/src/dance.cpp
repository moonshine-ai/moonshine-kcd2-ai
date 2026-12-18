#include "dance.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <vector>

namespace moonshine {
namespace {

std::string lower_ascii(std::string_view s) {
    std::string out(s);
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

int pick_dance_variant(std::string_view soul, int met) {
    std::uint64_t h = static_cast<std::uint64_t>(std::max(0, met));
    for (unsigned char c : soul) {
        h = (h * 33u + c) % 1000003u;
    }
    return static_cast<int>(h % 2u) + 1;
}

bool has_completed_quest_for_soul(const SoulRecord& record) {
    for (const auto& [qid, status] : record.quests) {
        if (status != "done") continue;
        bool abandoned = false;
        for (const auto& [hid, how] : record.hows) {
            if (hid == qid && how == "abandoned") {
                abandoned = true;
                break;
            }
        }
        if (!abandoned) return true;
    }
    return false;
}

bool has_danced_before(const SoulRecord& record) {
    for (const auto& [k, v] : record.stats) {
        if (k == "danced" && v > 0.0) return true;
    }
    return false;
}

}  // namespace

int soul_hash_mod10(std::string_view soul) {
    if (soul.empty()) return 1;
    std::uint64_t h = 0;
    for (unsigned char c : soul) {
        h = (h * 131u + c) % 1000003u;
    }
    return static_cast<int>(h % 10u);
}

bool asks_to_dance(std::string_view said) {
    if (said.empty()) return false;
    std::string norm;
    norm.reserve(said.size() + 2);
    norm.push_back(' ');
    bool prev_space = true;
    int words = 0;
    for (char raw : said) {
        const unsigned char uc = static_cast<unsigned char>(raw);
        if (raw == '\'' || raw == '\x19') continue;  // fold "let's" -> "lets", "don't" -> "dont"
        if (std::isalnum(uc)) {
            if (prev_space) ++words;
            norm.push_back(static_cast<char>(std::tolower(uc)));
            prev_space = false;
        } else if (!prev_space) {
            norm.push_back(' ');
            prev_space = true;
        }
    }
    if (!prev_space) norm.push_back(' ');
    if (words == 0 || words > 16) return false;
    if (norm.find(" dance ") == std::string::npos &&
        norm.find(" dancing ") == std::string::npos) {
        return false;
    }

    // Reject negations and third-person / informational questions.
    static constexpr std::string_view kReject[] = {
        " not ", " dont ", " never ", " cannot ", " cant ", " wont ",
        " where ", " who ", " whom ", " whose ", " when ", " why ",
        " did ", " was ", " were ", " tell me ", " know how ",
        " seen ", " saw ", " heard ", " watch ",
    };
    for (std::string_view bad : kReject) {
        if (norm.find(bad) != std::string::npos) return false;
    }

    static constexpr std::string_view kInvites[] = {
        " care to dance ",
        " care for a dance ",
        " like to dance ",
        " want to dance ",
        " love to dance ",
        " shall we dance ",
        " have this dance ",
        " fancy a dance ",
        " how about a dance ",
        " up for a dance ",
        " dance with me ",
        " come dance ",
        " come and dance ",
        " lets dance ",
        " let us dance ",
        " join me for a dance ",
        " join me in a dance ",
        " take a turn on the floor ",
    };
    for (std::string_view phrase : kInvites) {
        if (norm.find(phrase) != std::string::npos) return true;
    }
    return norm == " dance " || norm == " a dance ";
}

bool reply_refuses_dance(std::string_view reply) {
    if (reply.empty()) return false;
    // Normalize apostrophes and punctuation to spaces while keeping contractions readable.
    std::string norm;
    norm.reserve(reply.size() + 2);
    norm.push_back(' ');
    bool last_space = true;
    for (std::size_t i = 0; i < reply.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(reply[i]);
        // Collapse UTF-8 right single quotation mark (U+2019: E2 80 99) and ASCII apostrophe.
        if (c == '\'') {
            continue;
        }
        if (c == 0xE2 && i + 2 < reply.size() &&
            static_cast<unsigned char>(reply[i + 1]) == 0x80 &&
            (static_cast<unsigned char>(reply[i + 2]) == 0x98 ||
             static_cast<unsigned char>(reply[i + 2]) == 0x99)) {
            i += 2;
            continue;
        }
        if (std::isalnum(c)) {
            norm.push_back(static_cast<char>(std::tolower(c)));
            last_space = false;
        } else if (!last_space) {
            norm.push_back(' ');
            last_space = true;
        }
    }
    if (!last_space) norm.push_back(' ');

    static constexpr std::string_view kRefusals[] = {
        " id rather ",
        " i would rather ",
        " rather not ",
        " rather scrub ",
        " rather be ",
        " not dancing ",
        " wont dance ",
        " will not dance ",
        " dont dance ",
        " do not dance ",
        " cant dance ",
        " cannot dance ",
        " no dance ",
        " no dancing ",
        " no use for dancing ",
        " no time for dancing ",
        " not one for dancing ",
        " not one for swaying ",
        " not in the mood ",
        " i decline ",
        " i must decline ",
        " i refuse ",
        " must refuse ",
        " no thank you ",
        " no thanks ",
        " find someone else ",
        " ask someone else ",
        " try someone else ",
        " leave me be ",
        " leave me alone ",
        " forget it ",
        " not with you ",
        " keep your feet ",
        " my feet ache ",
        " too tired to dance ",
        " im married ",
        " i am married ",
        " my husband ",
        " my wife ",
        " better things to do ",
        " hold my ground ",
        " duties to see to ",
        " ill pass ",
        " i will pass ",
        " better stay ",
        " poor choice ",
        " not interested ",
        " no time for ",
        " save it ",
        " maybe another time ",
        " another time ",
        " some other time ",
        " note the user ",
        " corrected response ",
        " strict adherence ",
    };
    for (std::string_view phrase : kRefusals) {
        if (norm.find(phrase) != std::string::npos) return true;
    }
    return false;
}

DanceVerdict evaluate_dance_request(std::string_view soul,
                                    const Persona& persona,
                                    const Approach& approach,
                                    std::string_view anim,
                                    const SoulRecord& record,
                                    const GuardPresence& guard_presence) {
    DanceVerdict out;
    out.variant = pick_dance_variant(soul, record.met);

    if (!approach.music) {
        out.reason_code = "no_music";
        out.direction =
            "[Henry asks you to dance, though there is no music playing here right now. "
            "Turn him down naturally in one short sentence, saying there isn't any music to dance to.]";
        return out;
    }
    if (approach.armed) {
        out.reason_code = "armed";
        out.direction =
            "[Henry asks you to dance while holding a drawn weapon in his hand. "
            "Refuse sharply in one short sentence and tell him to put his steel away first.]";
        return out;
    }

    const double rch = approach.charisma >= 0.0 ? approach.charisma : 0.5;
    const double bld = approach.blood >= 0.0 ? approach.blood : 0.0;
    const double drt = approach.dirt >= 0.0 ? approach.dirt : 0.0;
    const double dru = approach.drink >= 0.0 ? approach.drink : 0.0;
    const int spc = approach.speech >= 0 ? approach.speech : 8;

    if (bld >= 0.30) {
        out.reason_code = "bloody";
        out.direction =
            "[Henry asks you to dance while covered in blood. "
            "Refuse plainly in one short sentence, telling him to wash the blood off himself first.]";
        return out;
    }
    if (drt > 0.85) {
        out.reason_code = "filthy";
        out.direction =
            "[Henry asks you to dance while filthy from head to foot. "
            "Refuse plainly in one short sentence, telling him to visit a bathhouse or wash trough first.]";
        return out;
    }
    if (dru > 0.85) {
        out.reason_code = "blind_drunk";
        out.direction =
            "[Henry asks you to dance while blind drunk and barely standing upright. "
            "Turn him down in one short sentence, telling him he can hardly keep his feet.]";
        return out;
    }

    const std::string gender = persona.dance.gender.empty() ? "male" : lower_ascii(persona.dance.gender);
    const std::string cls = lower_ascii(persona.dance.social_class);
    const std::string occ = lower_ascii(persona.dance.occupation);
    const std::string age = lower_ascii(persona.dance.age);
    const std::string& spouse_soul = persona.dance.spouse_soul;

    if (cls == "priest" || cls == "monk" || occ == "priest" || occ == "monk" || occ == "nun") {
        out.reason_code = "clergy";
        out.direction =
            "[Henry asks you to dance. Refuse gently or firmly in one short sentence in keeping "
            "with your holy vows and calling.]";
        return out;
    }
    if (age == "elderly") {
        out.reason_code = "elderly";
        out.direction =
            "[Henry asks you to dance. Decline in character in one short sentence, saying your "
            "knees or dancing days are behind you.]";
        return out;
    }

    const double rel_eff = approach.relationship >= 0.0 ? approach.relationship : 0.5;
    if (rel_eff < 0.30 || (approach.faction_rep >= 0.0 && approach.faction_rep < 0.25)) {
        out.reason_code = "hostile";
        out.direction =
            "[Henry asks you to dance, though you bear him ill will. Refuse coldly in one short sentence.]";
        return out;
    }
    if (persona.scripted.kb_gate == KbGate::Owed) {
        out.reason_code = "owed_errand";
        out.direction =
            "[Henry asks you to dance while he still owes you the errand he promised to do. "
            "Turn him down in one short sentence and remind him to see to your business first.]";
        return out;
    }

    const bool friendly = (record.met >= 2) || (rel_eff >= 0.65) ||
                          has_completed_quest_for_soul(record) || has_danced_before(record);
    const std::string anim_lo = lower_ascii(anim);

    if (cls == "guard" || cls == "guardleader" || cls == "soldier" ||
        cls == "soldier_crimeauthority" || cls == "catchpole" || cls == "bailiff" ||
        cls == "huntsman_crimeauthority" || cls == "officer") {
        const bool off_duty =
            friendly && (approach.activity == "drinking" || approach.activity == "resting" ||
                         anim_lo.find("drink") != std::string::npos ||
                         anim_lo.find("party") != std::string::npos ||
                         anim_lo.find("sit") != std::string::npos);
        if (!off_duty) {
            out.reason_code = "on_duty";
            out.direction =
                "[Henry asks you to dance while you are on watch or duty. "
                "Refuse briskly in one short sentence, saying you are on duty.]";
            return out;
        }
    }

    if (!spouse_soul.empty()) {
        if (guard_presence.nearby_souls.find(spouse_soul) != guard_presence.nearby_souls.end()) {
            const std::string sp_label =
                !persona.dance.spouse_name.empty()
                    ? persona.dance.spouse_name
                    : (gender == "female" ? "your husband" : "your wife");
            out.reason_code = "spouse_nearby";
            out.direction =
                "[Henry asks you to dance right while " + sp_label +
                " is standing nearby. Refuse in one short sentence, pointing out that " +
                sp_label + " is right here.]";
            return out;
        }
        if (cls == "nobleman") {
            out.reason_code = "married_noble";
            out.direction =
                "[Henry asks you to dance. Refuse with polite noble propriety in one short "
                "sentence, as a married person of rank.]";
            return out;
        }
        if (!(friendly && rch >= 0.45 && bld < 0.15 && drt <= 0.50)) {
            const std::string sp_word = (gender == "female") ? "husband" : "wife";
            out.reason_code = "married";
            out.direction =
                "[Henry asks you to dance. Turn him down in character in one short sentence, "
                "mentioning you are spoken for and have a " + sp_word + ".]";
            return out;
        }
    }

    if (gender == "male") {
        const bool rowdy_comrade =
            friendly && (dru >= 0.20 || approach.activity == "drinking" ||
                         anim_lo.find("drink") != std::string::npos ||
                         anim_lo.find("party") != std::string::npos);
        const bool romantic_male =
            spouse_soul.empty() &&
            (soul == "ttro_cernyBartos" || soul == "tkop_ptacek" || cls == "musician" ||
             occ == "musician" || soul_hash_mod10(soul) == 0);
        if (!rowdy_comrade && !romantic_male) {
            out.reason_code = "male_decline";
            out.direction =
                "[Henry just asked you to dance with him. Tell him no in one short spoken "
                "sentence — you are not one for dancing with another man.]";
            return out;
        }
        if (rowdy_comrade && !romantic_male) {
            out.accepted = true;
            out.reason_code = "comrade";
            out.direction =
                "[Henry invites you to join him for a lively tavern dance, and you are glad to "
                "take a turn with a comrade. Accept cheerfully in one short spoken sentence "
                "(under 12 words).]";
            return out;
        }
    }

    bool class_ok = false;
    if (cls == "bathhousemaid" || cls == "bathhouseabbess" || cls == "wench" ||
        cls == "bartender" || cls == "gypsy" || cls == "musician") {
        class_ok = (rch >= 0.18 && drt <= 0.70 && bld < 0.25 && rel_eff >= 0.35);
        if (!class_ok) {
            out.reason_code = "unkempt";
            out.direction =
                "[Henry asks you to dance, looking too rough and unkempt even for a tavern floor. "
                "Turn him down wryly in one short sentence, telling him to smarten himself up first.]";
            return out;
        }
    } else if (cls == "nobleman") {
        class_ok = (rch >= 0.68 && drt <= 0.20 && bld < 0.05 && dru <= 0.45 &&
                    (friendly || rel_eff >= 0.65 || spc >= 16));
        if (!class_ok) {
            out.reason_code = "low_station";
            out.direction =
                "[Henry asks you to dance, though his attire or station falls short of courtly "
                "standards. Decline with cool highborn poise in one short sentence.]";
            return out;
        }
    } else if (cls == "townsman" || cls == "merchant" || cls == "apothecary" ||
               cls == "tailor" || cls == "scribe" || cls == "innkeeper" ||
               cls == "armorer" || cls == "weaponsmith" || cls == "saddler" ||
               cls == "shoemaker" || cls == "tanner" || cls == "butcher" ||
               cls == "craftsman") {
        class_ok = (drt <= 0.35 && bld < 0.10 &&
                    ((rch >= 0.52 && (friendly || spc >= 12)) ||
                     (friendly && rch >= 0.40 && rel_eff >= 0.60)));
        if (!class_ok) {
            out.reason_code = "underdressed";
            out.direction =
                "[Henry asks you to dance, though a respectable burgher wouldn't take the floor "
                "with someone in his state or strangers' clothes. Decline politely or primly in "
                "one short sentence.]";
            return out;
        }
    } else {
        class_ok = (drt <= 0.55 && bld < 0.15 && rel_eff >= 0.45 &&
                    (rch >= 0.32 || (friendly && rch >= 0.22)));
        if (!class_ok) {
            out.reason_code = "underdressed";
            out.direction =
                "[Henry asks you to dance, though he looks too scruffy or unfamiliar for you to "
                "take his hand. Turn him down plainly in one short sentence.]";
            return out;
        }
    }

    out.accepted = true;
    out.reason_code = "ok";
    out.direction =
        "[Henry invites you to dance while the music plays, and you are happy to join him for "
        "a turn on the floor. Accept warmly in character in one short spoken sentence (under 12 words).]";
    return out;
}

}  // namespace moonshine
