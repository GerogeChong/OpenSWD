#include "event.hpp"

namespace story {
static Result execute(State& state, Host& host) {
    const Page& page = *state.suspended;
    while (state.cursor < page.count) {
        const auto& step = page.steps[state.cursor++];
        switch (step.op) {
        case Op::setFlag: state.flags |= static_cast<unsigned>(step.a); break;
        case Op::add: host.add(step.a, step.b); break;
        case Op::sound: host.sound(step.asset, step.a, step.b, step.c); break;
        case Op::battle:
            if(host.battle(step.a)==BattleResult::pending) return Result::awaitingVictory;
            break;
        }
    }
    state.suspended = nullptr;
    state.cursor = 0;
    return Result::finished;
}

Result dispatch(const Event& event, State& state, Host& host, Trigger input,
                int region, bool follower) {
    if (state.suspended) return Result::awaitingVictory;
    // Highest eligible page wins even if its trigger does not match this input.
    for (auto i = event.count; i > 0; --i) {
        const Page& page = event.pages[i - 1];
        if ((state.flags & page.requiredFlags) != page.requiredFlags) continue;
        if (!page.count || page.trigger != input || (page.region && page.region != region)
            || (follower && !page.followerContact)) return Result::idle;
        state.suspended = &page;
        return execute(state, host);
    }
    return Result::idle;
}

Result victory(State& state, Host& host) {
    return state.suspended ? execute(state, host) : Result::idle;
}
} // namespace story
