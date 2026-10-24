#pragma once

#include "Types.hpp"
#include <functional>

namespace aether
{

    class Fsm
    {

    public:
        // Default constructor
        Fsm();

        // Disable copy
        Fsm(const Fsm &) = delete;
        Fsm &operator=(const Fsm &) = delete;

        // Disable move
        Fsm(Fsm &&) = delete;
        Fsm &operator=(Fsm &&) = delete;

        // Process an event.
        // Returns false and leaves state unchanged on invalid events.
        bool handleEvent(Event event);

        // Get current state
        [[nodiscard]] State getCurrentState() const;

        // Register state change callback
        void setOnStateChangeCallback(
            std::function<void(State, State)> callback);

    private:
        State m_currentState = State::IDLE;

        std::function<void(State, State)> m_onStateChangeCallback;
    };

}
