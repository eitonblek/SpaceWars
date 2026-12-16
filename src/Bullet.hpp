#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
public:
    float x, y;
    float velocityX, velocityY;
    float lifespan; 
    bool isEnemy; 
    sf::RectangleShape shape;

    // Notice there is no logic here, just the names of the functions!
    Bullet(float startX, float startY, float angle, bool isEnemyBullet = false);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
};