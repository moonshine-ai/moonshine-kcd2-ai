// Deterministic partner evaluation and phrase detection for couple dancing.
//
// Matches `Moonshine.CanNpcDance` in `mod/src/emit.cpp` so Tier 1 and Tier 2
// make the exact same accept/refuse decisions without any new relationship
// score system ("the model never decides a fact").

#ifndef MOONSHINE_DANCE_H
#define MOONSHINE_DANCE_H

#include <string>
#include <string_view>
#include <vector>

#include "approach.h"
#include "command.h"
#include "llm.h"
#include "memory.h"
#include "prompt.h"

namespace moonshine {

struct DanceVerdict {
    bool accepted = false;
    int variant = 1;           // 1 or 2 (`variant_01` / `variant_02`)
    std::string reason_code;   // "ok", "comrade", "no_music", "armed", "bloody", ...
    std::string direction;     // Bracketed [...] direction appended for Qwen3-4B
};

// Bit-exact match of `Moonshine.SoulHashMod10` in Lua (`(h * 131 + byte) % 1000003 % 10`).
int soul_hash_mod10(std::string_view soul);

// Fast (< 1 us, zero-LLM) detector for natural spoken or typed dance invitations
// ("Care to dance?", "Shall we dance?", "Dance with me", "Would you like to dance?"),
// excluding third-person / informational questions ("Where was the dance?", "Did they dance?").
bool asks_to_dance(std::string_view said);

// Standalone 2-message classifier asking the LLM whether an NPC's spoken reply to a dance
// invitation is an acceptance (YES) or a refusal/deflection (NO).
std::vector<Message> dance_judge_messages(std::string_view reply);

// Deterministic partner acceptance / refusal evaluation.
DanceVerdict evaluate_dance_request(std::string_view soul,
                                    const Persona& persona,
                                    const Approach& approach,
                                    std::string_view anim,
                                    const SoulRecord& record,
                                    const GuardPresence& guard_presence,
                                    bool male_dance_bias = true,
                                    std::string_view role = "lead");

}  // namespace moonshine

#endif  // MOONSHINE_DANCE_H
