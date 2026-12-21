#include "Game.h"
#include <optional>
#include <iostream>
#include <fstream>

enum class AppState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "River Raid");
    window.setFramerateLimit(60);
    Game game;
    Menu menu(800.f, 600.f);
    AppState state = AppState::Menu;
    int lastScore = 0;
    std::ifstream scoreFile("wyniki.txt");
    scoreFile >> lastScore;

    sf::Clock clock;
    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (state == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        switch (menu.getSelectedItem()) {
                        case 0:
                            state = AppState::Playing;
                            break;
                        case 1:
                            if (game.loadFromFile("zapis.txt")) {
                                state = AppState::Playing;
                            }
                            break;
                        case 2:
                            state = AppState::Scores;
                            break;
                        case 3:
                            state = AppState::Exiting;
                            break;
                        }
                    }
                } else if (state == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        state = AppState::Exiting;
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        if (!game.saveToFile("zapis.txt")) {
                            std::cout << "Nie udalo sie zapisac gry\n";
                        }
                    }
                } else if (state == AppState::Scores &&
                           (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                            keyPressed->scancode == sf::Keyboard::Scancode::Enter)) {
                    state = AppState::Menu;
                }
            }
        }

        if (state == AppState::Exiting) {
            window.close();
        }
        if (!window.isOpen()) {
            break;
        }

        sf::Time dt = clock.restart();
        if (state == AppState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                std::ofstream resultsFile("wyniki.txt");
                if (resultsFile) {
                    resultsFile << game.getScore();
                } else {
                    std::cout << "Nie udalo sie zapisac wynikow\n";
                }
                window.close();
            }
        }

        window.clear();
        if (state == AppState::Menu) {
            menu.draw(window);
        } else if (state == AppState::Playing) {
            game.render(window);
        } else if (state == AppState::Scores) {
            menu.drawScores(window, lastScore);
        }
        window.display();
    }

    return 0;
}