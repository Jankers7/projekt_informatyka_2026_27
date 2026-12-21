#include "Game.h"
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <cstdlib>
#include <fstream>

Menu::Menu(float width, float height) {
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf") &&
        !font.openFromFile("arial.ttf")) {
        std::cout << "BLAD czcionki menu\n";
    }

    const std::string labels[MAX_LICZBA_OPCJI] = {
        "Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"
    };
    const float heights[MAX_LICZBA_OPCJI] = {
        height / 5.f, height * 2.f / 5.f,
        height * 3.f / 5.f, height * 4.f / 5.f
    };

    for (int i = 0; i < MAX_LICZBA_OPCJI; i++) {
        sf::Text text(font);
        text.setString(labels[i]);
        text.setPosition({width / 3.f, heights[i]});
        text.setFillColor(i == selectedItem ? sf::Color::Cyan : sf::Color::White);
        if (i == selectedItem) {
            text.setStyle(sf::Text::Style::Bold);
        }
        menu.push_back(text);
    }
}

void Menu::przesunG() {
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Style::Regular);
    selectedItem = (selectedItem - 1 + MAX_LICZBA_OPCJI) % MAX_LICZBA_OPCJI;
    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Style::Bold);
}

void Menu::przesunD() {
    menu[selectedItem].setFillColor(sf::Color::White);
    menu[selectedItem].setStyle(sf::Text::Style::Regular);
    selectedItem = (selectedItem + 1) % MAX_LICZBA_OPCJI;
    menu[selectedItem].setFillColor(sf::Color::Cyan);
    menu[selectedItem].setStyle(sf::Text::Style::Bold);
}

int Menu::getSelectedItem() const {
    return selectedItem;
}

void Menu::draw(sf::RenderWindow& window) {
    for (const auto& item : menu) {
        window.draw(item);
    }
}

void Menu::drawScores(sf::RenderTarget& target, int lastScore) const {
    sf::Text text(font);
    text.setString("Ostatni wynik: " + std::to_string(lastScore) +
                   "\n\nEnter lub Esc - powrot");
    text.setCharacterSize(28);
    text.setFillColor(sf::Color::White);
    text.setPosition({80.f, 180.f});
    target.draw(text);
}

Player::Player(float startX, float startY, float w, float h, float s)
    : x(startX), y(startY), width(w), height(h), speed(s) {
    shape.setSize(sf::Vector2f({width, height}));
    shape.setPosition({x, y});
    shape.setOrigin({width / 2, height / 2});
    shape.setFillColor(sf::Color::White);
}

void Player::moveleft() {
    x -= speed;
    shape.setPosition({x, y});
}

void Player::moveright() {
    x += speed;
    shape.setPosition({x, y});
}

void Player::clamptobounds(float windowWidth) {
    if (x - width / 2 < 0) {
        x = width / 2;
    } else if (x + width / 2 > windowWidth) {
        x = windowWidth - width / 2;
    }
    shape.setPosition({x, y});
}

void Player::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
    shape.setPosition({x, y});
}

void Player::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

void Game::update(sf::Time dt) {
    if (m_gameOver) {
        return;
    }
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        m_player.moveleft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        m_player.moveright();
    }
    m_player.clamptobounds(windowWidth);

    if(m_bulletCooldown > 0) {
        m_bulletCooldown -= dt.asSeconds();
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && m_bulletCooldown <= 0) {
        m_bullets.emplace_back(m_player.getX(), m_player.getY() - 10, 10);
        m_bulletCooldown = 0.25f;
    }
    for(auto& bullet : m_bullets) {
        bullet.update();
    }
    std::erase_if(m_bullets, [this](const Bullet& bullet) {
        return bullet.isOffScreen(windowHeight);
    });
    m_spawnTimer -= dt.asSeconds();
    if (m_spawnTimer <= 0.f) {
        float randomX = static_cast<float>(50 + (std::rand() % 700));

        if (std::rand() % 2 == 0) {
            m_enemies.emplace_back(randomX, -30.f, 2.0f, 2, sf::Color::White);
            m_enemies.back().setTexture(m_slowEnemyTex);
        } else {
            m_enemies.emplace_back(randomX, -30.f, 4.0f, 1, sf::Color::White);
            m_enemies.back().setTexture(m_fastEnemyTex);
        }

        m_spawnTimer = 1.5f; //wrog co 1.5 sekundy 
    }
    for (auto& enemy : m_enemies) {
        enemy.update();
    }

    for (auto& enemy : m_enemies) {
        if (enemy.isDestroyed()) continue;

        for (auto& bullet : m_bullets) {
            float dx = std::abs(bullet.getX() - enemy.getX());
            float dy = std::abs(bullet.getY() - enemy.getY());

            if (dx < 22.5f && dy < 25.f) {
                enemy.hit();
                bullet = Bullet(-100.f, -100.f, 0.f);
                if (enemy.isDestroyed()) {
                    m_score += 1;
                    m_scoreText.setString("Punkty: " + std::to_string(m_score));
                    break;
                }
            }
        }
    }

    for (const auto& enemy : m_enemies) {
        if (enemy.isDestroyed()) continue;

        float dx = std::abs(m_player.getX() - enemy.getX());
        float dy = std::abs(m_player.getY() - enemy.getY());

        if (dx < 45.f && dy < 30.f) {
            m_gameOver = true;
        }
    }

    std::erase_if(m_enemies, [this](const Enemy& enemy) {
        return enemy.isDestroyed() || enemy.isOffScreen(windowHeight);
    });
}

void Game::render(sf::RenderTarget& target) const {
    m_player.draw(target);
    for(const auto& bullet : m_bullets) {
        bullet.draw(target);
    }

    for (const auto& enemy : m_enemies) {
        enemy.draw(target);
    }
    target.draw(m_scoreText);
}

Bullet::Bullet(float startX, float startY, float s)
    : x(startX), y(startY), speed(s) {
    shape.setSize(sf::Vector2f({5, 10}));
    shape.setPosition({x, y});
    shape.setOrigin({2.5f, 5});
    shape.setFillColor(sf::Color::Yellow);
}

void Bullet::update() {
    y -= speed;
    shape.setPosition({x, y});
}

bool Bullet::isOffScreen(float windowHeight) const {
    return y < 0 || y > windowHeight;
}

void Bullet::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

Enemy::Enemy(float startX, float startY, float s, int health, sf::Color color)
    : x(startX), y(startY), speed(s), hp(health) {
    shape.setSize({40.f, 40.f});
    shape.setPosition({x, y});
    shape.setOrigin({20.f, 20.f});
    shape.setFillColor(color);
}

void Enemy::update() {
    y += speed;
    shape.setPosition({x, y});
}

void Enemy::hit() {
    hp--;
    if (hp <= 0) {
        destroyed = true;
    }
}

void Enemy::draw(sf::RenderTarget& target) const {
    if (!destroyed) {
        target.draw(shape);
    }
}

void Player::setTexture(const sf::Texture& texture) {
    shape.setTexture(&texture);
    shape.setFillColor(sf::Color::White);
}

void Enemy::setTexture(const sf::Texture& texture) {
    shape.setTexture(&texture);
    shape.setFillColor(sf::Color::White);
}

Game::Game() : m_player(windowWidth / 2, windowHeight - 50, 50, 50, 5) {
    if (!m_playerTex.loadFromFile("samolocik_bez_tla.png")) std::cout << "BLAD samolocik\n";
    if (!m_slowEnemyTex.loadFromFile("wolna_lodka_bez_tla.png")) std::cout << "BLAD wolna\n";
    if (!m_fastEnemyTex.loadFromFile("szybka_lodka_bez_tla.png")) std::cout << "BLAD szybka\n";
    m_player.setTexture(m_playerTex);
    if (!m_font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        std::cout << "BLAD czcionki\n";
    }
    m_scoreText.setCharacterSize(24);
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition({10.f, 10.f});
    m_scoreText.setString("Punkty: 0");
}

int Game::getScore() const {
    return m_score;
}

bool Game::isGameOver() const {
    return m_gameOver;
}

bool Game::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    file << m_score << '\n';
    file << m_player.getX() << ' ' << m_player.getY() << '\n';
    file << m_enemies.size() << '\n';
    for (const auto& enemy : m_enemies) {
        file << enemy.getX() << ' ' << enemy.getY() << ' '
             << enemy.getSpeed() << ' ' << enemy.getHp() << '\n';
    }
    return static_cast<bool>(file);
}

bool Game::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    int score;
    float playerX;
    float playerY;
    int enemyCount;
    if (!(file >> score >> playerX >> playerY >> enemyCount) || enemyCount < 0) {
        return false;
    }

    std::vector<Enemy> loadedEnemies;
    for (int i = 0; i < enemyCount; i++) {
        float x;
        float y;
        float speed;
        int hp;
        if (!(file >> x >> y >> speed >> hp)) {
            return false;
        }

        loadedEnemies.emplace_back(x, y, speed, hp, sf::Color::White);
        if (speed < 3.0f) {
            loadedEnemies.back().setTexture(m_slowEnemyTex);
        } else {
            loadedEnemies.back().setTexture(m_fastEnemyTex);
        }
    }

    m_bullets.clear();
    m_enemies = loadedEnemies;
    m_gameOver = false;
    m_score = score;
    m_scoreText.setString("Punkty: " + std::to_string(m_score));
    m_player.setPosition(playerX, playerY);
    m_player.setTexture(m_playerTex);
    m_spawnTimer = 1.5f;
    m_bulletCooldown = 0.25f;
    return true;
}