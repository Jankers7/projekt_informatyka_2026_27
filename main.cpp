#include "Game.h"
#include <optional>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "River Raid");
    window.setFramerateLimit(60);
    Game game;

    sf::Clock clock;
    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        sf::Time dt = clock.restart();
        game.update(dt);

        window.clear();
        game.render(window);
        window.display();
    }

    return 0;
}