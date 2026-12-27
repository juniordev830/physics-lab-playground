#include "window_title.hpp"

#include <cstdlib>
#include <iostream>

namespace {
void require(bool condition, const char* detail) {
    if (!condition) {
        std::cerr << detail << '\n';
        std::exit(EXIT_FAILURE);
    }
}
}

int main() {
    lab::WindowTitleRefresh refresh;
    require(refresh.next(false), "initial title should be displayed immediately");
    for (int i = 0; i < 12; ++i)
        require(!refresh.next(false), "steady title refresh should be throttled");
    require(refresh.next(true), "pause or resume should update title in the same frame");
    require(refresh.next(true), "consecutive controls should update immediately");
    for (int i = 0; i < 29; ++i)
        require(!refresh.next(false), "periodic refresh should restart after state changes");
    require(refresh.next(false), "steady title refresh should occur after 30 frames");
    require(!refresh.next(false), "periodic update should reset counter");
    return EXIT_SUCCESS;
}
