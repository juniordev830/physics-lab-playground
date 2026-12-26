#include "physics.hpp"
#include "simulation_clock.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using lab::Ball;
using lab::PhysicsWorld;

static void check(bool condition) {
    if (!condition) throw std::runtime_error("Physics regression check failed");
}

static void check_clock(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

static void test_clock() {
    using lab::SimulationClock;
    constexpr double half = SimulationClock::step_seconds / 2.0;
    int steps = 0;
    auto tick = [&](double dt) {
        check_clock(dt == SimulationClock::step_seconds, "step must stay fixed");
        ++steps;
    };
    SimulationClock clock;
    check_clock(!clock.paused(), "lab starts running");
    clock.advance(half, tick);
    clock.toggle_pause();
    check_clock(clock.paused(), "pause suspends the clock");
    clock.advance(100.0, tick);
    clock.advance(100.0, tick);
    check_clock(steps == 0, "paused frames must not advance");
    clock.toggle_pause();
    clock.advance(100.0, tick);
    check_clock(steps == 0, "resume must not consume the measured pause interval");
    clock.advance(half, tick);
    check_clock(steps == 1, "resume keeps the pre-pause fraction");

    clock.advance(half, tick);
    clock.toggle_pause();
    clock.reset();
    check_clock(!clock.paused(), "reset resumes a paused lab");
    clock.advance(100.0, tick);
    check_clock(steps == 1, "reset must not consume the previous interval");
    clock.advance(half, tick);
    check_clock(steps == 1, "reset must also discard the accumulated fraction");
    clock.advance(half, tick);
    check_clock(steps == 2, "clock advances normally after reset");

    clock.toggle_pause();
    clock.toggle_pause();
    clock.advance(100.0, tick);
    check_clock(steps == 2, "consecutive toggles cannot restore an old interval");

    // Focus loss may be reported more than once, including while manually paused.
    // It must never resume the lab or consume time until an explicit toggle.
    SimulationClock focus;
    int focus_steps = 0;
    auto focus_tick = [&](double) { ++focus_steps; };
    focus.advance(half, focus_tick);
    focus.pause();
    focus.pause();
    check_clock(focus.paused(), "repeated focus loss must remain paused");
    focus.advance(100.0, focus_tick);
    focus.advance(100.0, focus_tick);
    check_clock(focus_steps == 0, "focus interruption must not advance particles");
    focus.toggle_pause();
    check_clock(!focus.paused(), "explicit resume after focus loss");
    focus.advance(100.0, focus_tick);
    check_clock(focus_steps == 0, "resume discards the interrupted interval");
    focus.advance(half, focus_tick);
    check_clock(focus_steps == 1, "focus pause preserves the prior fraction");
    focus.toggle_pause();
    focus.pause();
    check_clock(focus.paused(), "focus loss during manual pause must not resume");

    SimulationClock capped;
    SimulationClock expected;
    int capped_steps = 0;
    int expected_steps = 0;
    capped.advance(100.0, [&](double) { ++capped_steps; });
    expected.advance(0.10, [&](double) { ++expected_steps; });
    check_clock(capped_steps > 0 && capped_steps == expected_steps,
                "ordinary active frames keep the existing elapsed-time cap");
}

int main() {
    test_clock();
    {
        PhysicsWorld world(200, 200, 120);
        world.add_ball({{100, 50}, {0, 0}, 10});
        world.step(.05);
        check(world.balls()[0].velocity.y > 0);
        check(world.balls()[0].position.y > 50);
    }
    {
        PhysicsWorld world(200, 200, 0, .8);
        world.add_ball({{10, 50}, {-100, 0}, 10});
        world.step(.02);
        check(std::abs(world.balls()[0].position.x - 10.0) < 1e-9);
        check(world.balls()[0].velocity.x > 0);
    }
    {
        PhysicsWorld world(200, 200, 0);
        world.add_ball({{100, 190}, {0, 100}, 10});
        world.step(.02);
        check(world.balls()[0].position.y <= 190);
        check(world.balls()[0].velocity.y < 0);
    }
    {
        PhysicsWorld world(200, 200, 0, .5);
        world.add_ball({{12, 188}, {-64, 64}, 10});
        world.add_ball({{188, 12}, {64, -64}, 10});
        world.step(1.0 / 32);
        const auto& left = world.balls()[0];
        const auto& right = world.balls()[1];
        check(left.position.x == 10 && left.position.y == 190);
        check(left.velocity.x == 32 && left.velocity.y == -32);
        check(right.position.x == 190 && right.position.y == 10);
        check(right.velocity.x == -32 && right.velocity.y == 32);
        world.step(1.0 / 32);
        check(left.position.x == 11 && left.position.y == 189);
        check(right.position.x == 189 && right.position.y == 11);
    }
    {
        PhysicsWorld world(200, 200, 0, .5);
        world.add_ball({{10, 190}, {-64, 0}, 10});
        world.step(0);
        check(world.balls()[0].velocity.x == -64);
        check(world.balls()[0].velocity.y == 0);
    }
    {
        PhysicsWorld world(300, 300, 0, 1);
        world.add_ball({{100, 100}, {80, 0}, 10});
        world.add_ball({{119, 100}, {-80, 0}, 10});
        world.step(.001);
        check(world.balls()[0].velocity.x < 0);
        check(world.balls()[1].velocity.x > 0);
    }
    {
        PhysicsWorld world(200, 200);
        bool badBall = false, badStep = false;
        try { world.add_ball({{100, 100}, {0, 0}, -1}); }
        catch (const std::invalid_argument&) { badBall = true; }
        try { world.step(-.1); }
        catch (const std::invalid_argument&) { badStep = true; }
        check(badBall && badStep);
    }
    {
        PhysicsWorld world(200, 200, 600);
        world.add_ball({{50, 50}, {3, 4}, 10});
        check(std::abs(world.kinetic_energy() - 12.5) < 1e-9);
        check(std::abs(world.gravity() - 600) < 1e-9);
        world.set_gravity(0);
        world.step(.02);
        check(std::abs(world.balls()[0].velocity.y - 4) < 1e-9);
        check(std::abs(world.kinetic_energy() - 12.5) < 1e-9);
        world.set_gravity(-50);
        world.step(.02);
        check(world.balls()[0].velocity.y < 4);
        world.clear();
        check(world.kinetic_energy() == 0.0);
    }
    {
        PhysicsWorld world(200, 200);
        for (double invalid : {std::numeric_limits<double>::infinity(), 2001.0, -2001.0}) {
            bool rejected = false;
            try { world.set_gravity(invalid); }
            catch (const std::invalid_argument&) { rejected = true; }
            check(rejected);
            check(world.gravity() == 600.0);
        }
    }
    std::cout << "Physics core tests passed" << std::endl;
}
