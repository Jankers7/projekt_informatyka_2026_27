#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System/Clock.hpp>
#include <vector>
#include <string>

class Player{
    private:
    float x,y;
    float width, height, speed;
    sf::RectangleShape shape;

    public:
    Player(float startX, float startY, float w, float h, float s);
    void moveleft();
    void moveright();
    void clamptobounds(float windowWidth);
    void draw (sf::RenderTarget& target) const;
    float getX() const { return x; };
    float getY() const { return y; };
    void setTexture(const sf::Texture& texture);
};

class Bullet {
    private:
    float x, y;
    float speed;
    sf::RectangleShape shape;

    public:
    Bullet(float startX, float startY, float s);
    void update();
    bool isOffScreen(float windowHeight) const;
    void draw(sf::RenderTarget& target) const;
    float getX() const { return x; };
    float getY() const { return y; };
};

class Enemy {
private:
    float x, y;
    float speed;
    int hp;
    bool destroyed = false;
    sf::RectangleShape shape;

public:
    Enemy(float startX, float startY, float s, int health, sf::Color color);
    void update();
    void hit();
    bool isDestroyed() const { return destroyed; }
    bool isOffScreen(float windowHeight) const { return y > windowHeight + 40.f; }
    void draw(sf::RenderTarget& target) const;
    float getX() const { return x; }
    float getY() const { return y; }
    void setTexture(const sf::Texture& texture);
};

class Game {
    private:
    float windowWidth = 800;
    float windowHeight = 600;
    Player m_player;
    std::vector<Bullet> m_bullets;
    float m_bulletCooldown = 0.25f;
    std::vector<Enemy> m_enemies;
    float m_spawnTimer = 0.f;
    bool m_gameOver = false;
    sf::Texture m_playerTex;
    sf::Texture m_slowEnemyTex;
    sf::Texture m_fastEnemyTex;
    

    public:
    Game();
    void update(sf::Time dt);
    void render (sf::RenderTarget& target) const;
};

