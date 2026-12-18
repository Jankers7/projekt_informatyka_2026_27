#include "Game.h"
#include <cmath>
#include <stdexcept>
#include <iostream>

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


Game::Game() : m_player(windowWidth / 2, windowHeight - 50, 50, 20, 5) {}

void Game::update(sf::Time dt) {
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
}

void Game::render(sf::RenderTarget& target) const {
    m_player.draw(target);
    for(const auto& bullet : m_bullets) {
        bullet.draw(target);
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