#include "Bullet.hpp"
#include <cmath>

// Tie the constructor logic to the Bullet class
Bullet::Bullet(float startX, float startY, float angle, bool isEnemyBullet) {
    x = startX;
    y = startY;
    isEnemy = isEnemyBullet;
    lifespan = 1.5f;
    
    float radians = angle * (3.14159265f / 180.0f);
    float speed = 1200.0f; 
    velocityX = std::cos(radians) * speed;
    velocityY = std::sin(radians) * speed;
    
    shape.setSize(sf::Vector2f(20.0f, 3.0f));
    if (isEnemy) shape.setFillColor(sf::Color::Red);
    else shape.setFillColor(sf::Color::Green);
    
    shape.setOrigin(sf::Vector2f(10.0f, 1.5f)); 
    shape.setRotation(sf::degrees(angle)); 
}

// Tie the update logic to the Bullet class
void Bullet::update(float deltaTime) {
    x += velocityX * deltaTime;
    y += velocityY * deltaTime;
    lifespan -= deltaTime;
    shape.setPosition(sf::Vector2f(x, y));
}

// Tie the draw logic to the Bullet class
void Bullet::draw(sf::RenderWindow& window) {
    window.draw(shape);
}