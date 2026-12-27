#include "physics.hpp"
#include "simulation_clock.hpp"
#include "window_title.hpp"

#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include <optional>
#include <string>

namespace {
constexpr unsigned WIDTH = 1100;
constexpr unsigned HEIGHT = 700;

void populate(lab::PhysicsWorld& world) {
    world.clear();
    for (int i = 0; i < 8; ++i) {
        world.add_ball({{140.0 + i * 94.0, 75.0 + (i % 3) * 48.0},
                        {32.0 + i * 6.0, -15.0}, 18.0 + (i % 4) * 6.0});
    }
}
} // namespace

int main() {
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Physics Lab Playground");
    window.setVerticalSyncEnabled(true);
    window.setKeyRepeatEnabled(false);
    lab::PhysicsWorld physics(WIDTH, HEIGHT);
    populate(physics);

    sf::Clock clock;
    lab::SimulationClock simulation_clock;
    lab::WindowTitleRefresh titleRefresh;
    const std::array<sf::Color, 6> palette = {
        sf::Color(88, 230, 248), sf::Color(255, 203, 107),
        sf::Color(255, 115, 154), sf::Color(153, 232, 129),
        sf::Color(172, 145, 255), sf::Color(255, 162, 102)
    };

    while (window.isOpen()) {
        const bool wasPaused = simulation_clock.paused();
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            if (event->is<sf::Event::FocusLost>()) {
                simulation_clock.pause();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                    break;
                }
                if (key->code == sf::Keyboard::Key::Space) simulation_clock.toggle_pause();
                if (key->code == sf::Keyboard::Key::G) {
                    physics.set_gravity(physics.gravity() == 0.0 ? 600.0 : 0.0);
                }
                if (key->code == sf::Keyboard::Key::R) {
                    populate(physics);
                    physics.set_gravity(600.0);
                    simulation_clock.reset();
                }
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left && physics.balls().size() < 120) {
                    const double x = mouse->position.x;
                    const double y = mouse->position.y;
                    const double r = 12.0 + (physics.balls().size() % 5) * 5.0;
                    physics.add_ball({{x, y}, {70.0 - r * 3.0, -170.0}, r});
                }
            }
        }

        if (!window.isOpen()) break;
        simulation_clock.advance(static_cast<double>(clock.restart().asSeconds()),
                                 [&](double step) { physics.step(step); });

        window.clear(sf::Color(12, 22, 39));
        for (int x = 0; x <= static_cast<int>(WIDTH); x += 50) {
            sf::RectangleShape line({1.0f, static_cast<float>(HEIGHT)});
            line.setPosition({static_cast<float>(x), 0.0f});
            line.setFillColor(sf::Color(40, 63, 78, 95));
            window.draw(line);
        }
        for (int y = 0; y <= static_cast<int>(HEIGHT); y += 50) {
            sf::RectangleShape line({static_cast<float>(WIDTH), 1.0f});
            line.setPosition({0.0f, static_cast<float>(y)});
            line.setFillColor(sf::Color(40, 63, 78, 95));
            window.draw(line);
        }

        const auto& bodies = physics.balls();
        for (std::size_t i = 0; i < bodies.size(); ++i) {
            const auto& ball = bodies[i];
            const float radius = static_cast<float>(ball.radius);
            sf::CircleShape shape(radius, 48);
            shape.setOrigin({radius, radius});
            shape.setPosition({static_cast<float>(ball.position.x), static_cast<float>(ball.position.y)});
            shape.setFillColor(palette[i % palette.size()]);
            shape.setOutlineThickness(2.0f);
            shape.setOutlineColor(sf::Color(222, 250, 255));
            window.draw(shape);
        }
        if (titleRefresh.next(wasPaused != simulation_clock.paused())) {
            window.setTitle("Physics Lab Playground | Particulas: " +
                std::to_string(bodies.size()) + (simulation_clock.paused() ? " | PAUSADO" : " | SIMULANDO") +
                " | Gravidade: " + std::to_string(static_cast<int>(physics.gravity())) +
                " | Energia: " + std::to_string(static_cast<int>(physics.kinetic_energy())) +
                " | G: gravidade" + std::string(simulation_clock.paused() ? " | Espaco: retomar" : " | Espaco: pausar") +
                " | R: reiniciar");
        }
        window.display();
    }
    return 0;
}
