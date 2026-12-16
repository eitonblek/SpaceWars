#pragma once
#include <SFML/Graphics.hpp>

class Entity {
public:
    float x, y;
    bool isActive = true;

    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderWindow& window) = 0; 
    virtual ~Entity() = default;
};