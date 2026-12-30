#pragma once
#include <cstddef>
#include <cstdint>

namespace story {
// Programs are immutable. Each instance owns its local flags and suspended cursor.
enum class Trigger { region, parallelRegion, contact, interact };
enum class Op { setFlag, add, sound, battle };
struct Instruction {
    Op op;
    int a = 0, b = 0, c = 0;
    const char* asset = nullptr;
};
struct Page {
    unsigned requiredFlags;
    Trigger trigger;
    int region;
    bool followerContact;
    const Instruction* steps;
    std::size_t count;
};
struct Event {
    int id;
    const Page* pages;
    std::size_t count;
};
struct State {
    unsigned flags = 0;
    const Page* suspended = nullptr;
    std::size_t cursor = 0;
};
enum class BattleResult { won, pending };
struct Host {
    virtual void add(int variable, int delta) = 0;
    virtual void sound(const char* asset, int volume, int pitch, int pan) = 0;
    // Exploration builds resolve every encounter immediately. A combat
    // host can instead return pending and call victory() after the fight.
    virtual BattleResult battle(int) { return BattleResult::won; }
protected:
    ~Host() = default;
};
enum class Result { idle, finished, awaitingVictory };
Result dispatch(const Event&, State&, Host&, Trigger, int region = 0, bool follower = false);
Result victory(State&, Host&);
} // namespace story
