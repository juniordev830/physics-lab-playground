#pragma once

namespace lab {

// Keep the status visible immediately on start and after a pause-state change,
// while limiting repeated operating-system title updates on ordinary frames.
class WindowTitleRefresh {
public:
    bool next(bool pause_changed) {
        if (first_ || pause_changed || ++frames_ >= 30) {
            first_ = false;
            frames_ = 0;
            return true;
        }
        return false;
    }

private:
    bool first_ = true;
    unsigned frames_ = 0;
};

} // namespace lab
