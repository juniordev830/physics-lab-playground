#pragma once

#include <algorithm>

namespace lab {

// The graphics loop supplies elapsed time; this state is independent of SFML.
class SimulationClock {
public:
    static constexpr double step_seconds = 1.0 / 120.0;

    bool paused() const { return paused_; }

    // External interruptions must only pause, even when already paused.
    void pause() {
        if (!paused_) toggle_pause();
    }

    void toggle_pause() {
        paused_ = !paused_;
        discard_elapsed_ = true;
    }

    void reset() {
        paused_ = false;
        accumulator_ = 0.0;
        discard_elapsed_ = true;
    }

    template <class Step>
    void advance(double elapsed, Step step) {
        // A control event was processed after this frame's measurement began.
        if (discard_elapsed_) {
            discard_elapsed_ = false;
            return;
        }
        if (paused_) return;
        accumulator_ += std::min(0.10, elapsed);
        while (accumulator_ >= step_seconds) {
            step(step_seconds);
            accumulator_ -= step_seconds;
        }
    }

private:
    bool paused_ = false;
    bool discard_elapsed_ = false;
    double accumulator_ = 0.0;
};

} // namespace lab
