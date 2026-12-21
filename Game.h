#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System/Clock.hpp>
#include <vector>
#include <string>

class Menu {
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    static const int MAX_LICZBA_OPCJI = 4;

    Menu(float width, float height);
    void przesunG();
    void przesunD();
    int getSelectedItem() const;
    void draw(sf::RenderWindow& window);
    void drawScores(sf::RenderTarget& target, int lastScore) const;
};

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
    void setPosition(float newX, float newY);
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
    float getSpeed() const { return speed; }
    int getHp() const { return hp; }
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
    int m_score = 0;
    sf::Font m_font;
    sf::Text m_scoreText{m_font};

    public:
    Game();
    void update(sf::Time dt);
    void render (sf::RenderTarget& target) const;
    int getScore() const;
    bool isGameOver() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

