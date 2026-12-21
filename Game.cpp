#include "Game.h"
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <cstdlib>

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
}