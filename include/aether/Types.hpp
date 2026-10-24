#pragma once

namespace aether
{

    enum class State
    {
        IDLE,
        BETTING,
        SPINNING,
        RESULT,
        PAYOUT,
        ERROR
    };

    enum class Event
    {
        START_BET,
        START_SPIN,
        FINISH_SPIN,
        START_PAYOUT,
        FINISH_PAYOUT,
        TRIGGER_ERROR,
        RESET
    };
}
