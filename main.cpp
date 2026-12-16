#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <SFML/Window.hpp>
#include <vector>
#include <algorithm>
#include <optional> // Required for SFML 3 events
#include <cstdlib>
#include <ctime>
#include <cstdint>
#include <iostream>

class Entity {
public:
    float x, y;
    bool isActive = true;

    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderWindow& window) = 0; 
    virtual ~Entity() = default;
};

class Bullet {
public:
    float x, y;
    float velocityX, velocityY;
    float lifespan = 1.5f; 
    bool isEnemy; 
    
    sf::RectangleShape shape;
    sf::VertexArray stars; 

    Bullet(float startX, float startY, float angle, bool isEnemyBullet = false) {
        x = startX;
        y = startY;
        isEnemy = isEnemyBullet;
        
        float radians = angle * (3.14159265f / 180.0f);
        float speed = 1200.0f; 
        velocityX = std::cos(radians) * speed;
        velocityY = std::sin(radians) * speed;
        
        shape.setSize(sf::Vector2f(20.0f, 3.0f));
        
        if (isEnemy) {
            shape.setFillColor(sf::Color::Red);
        } else {
            shape.setFillColor(sf::Color::Green);
        }
        
        shape.setOrigin(sf::Vector2f(10.0f, 1.5f)); 
        shape.setRotation(sf::degrees(angle)); 
    }

    void update(float deltaTime) {
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
        lifespan -= deltaTime;
        shape.setPosition(sf::Vector2f(x, y));
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }
};

class Particle {
public:
    float x, y;
    float velocityX, velocityY;
    float lifespan;
    float maxLifespan;
    sf::RectangleShape shape;
    sf::Color baseColor;

    Particle(float startX, float startY, sf::Color color) {
        x = startX;
        y = startY;
        baseColor = color;
        
        float angle = (std::rand() % 360) * (3.14159265f / 180.0f);
        float speed = 50.0f + (std::rand() % 300); 
        
        velocityX = std::cos(angle) * speed;
        velocityY = std::sin(angle) * speed;
        
        maxLifespan = 0.5f + ((std::rand() % 100) / 100.0f);
        lifespan = maxLifespan;
        
        shape.setSize(sf::Vector2f(4.0f, 4.0f));
        shape.setOrigin(sf::Vector2f(2.0f, 2.0f));
        shape.setFillColor(baseColor);
    }

    void update(float deltaTime) {
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
        lifespan -= deltaTime;
        
        float lifeRatio = lifespan / maxLifespan;
        if (lifeRatio < 0.0f) lifeRatio = 0.0f;
        
        shape.setFillColor(sf::Color(
            baseColor.r, 
            baseColor.g, 
            baseColor.b, 
            static_cast<std::uint8_t>(255 * lifeRatio) 
        ));
        
        shape.setPosition(sf::Vector2f(x, y));
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }
};

class Asteroid : public Entity {
public:
    float velocityX, velocityY;
    float rotationSpeed;
    float radius = 0.0f; 
    sf::ConvexShape shape;

    Asteroid(float startX, float startY) {
        x = startX;
        y = startY;

        velocityX = (std::rand() % 100) - 50.0f;
        velocityY = (std::rand() % 100) - 50.0f;
        rotationSpeed = (std::rand() % 100) - 50.0f; 

        int points = 8 + (std::rand() % 5);
        shape.setPointCount(points);
        
        float maxRadius = 0.0f; 
        
        for (int i = 0; i < points; ++i) {
            float sliceAngle = i * (3.14159265f * 2.0f / points);
            float dist = 30.0f + (std::rand() % 30); 
            
            if (dist > maxRadius) maxRadius = dist; 
            
            float pointX = std::cos(sliceAngle) * dist;
            float pointY = std::sin(sliceAngle) * dist;
            
            shape.setPoint(i, sf::Vector2f(pointX, pointY));
        }
        
        radius = maxRadius; 

        shape.setFillColor(sf::Color(87, 59, 49));
        shape.setOutlineThickness(2.0f);
        shape.setOutlineColor(sf::Color::Black);
    }

    void update(float deltaTime) override {
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
        
        shape.rotate(sf::degrees(rotationSpeed * deltaTime));

        if (x < -100.0f) x = 8100.0f;
        if (x > 8100.0f) x = -100.0f;
        if (y < -100.0f) y = 8100.0f;
        if (y > 8100.0f) y = -100.0f;

        shape.setPosition(sf::Vector2f(x, y));
    }

    void draw(sf::RenderWindow& window) override {
        window.draw(shape);
    }
};


class EnemyShip : public Entity {
private:
    float angle = 0.0f;
    float speed = 200.0f;
    float shootCooldown = 2.0f;
    float health = 50.0f;
    float MAX_HEALTH = 50.0f;
    bool justFired = false;
    sf::ConvexShape shape;

public:
    EnemyShip(float startX, float startY) {
        x = startX;
        y = startY;

        shape.setPointCount(11);
        shape.setPoint(0, sf::Vector2f(20.f, 0.f));
        shape.setPoint(1, sf::Vector2f(3.f, 10.f));
        shape.setPoint(2, sf::Vector2f(-5.f, 6.f));
        shape.setPoint(3, sf::Vector2f(-4.f, 4.f));
        shape.setPoint(4, sf::Vector2f(5.f, 3.f));
        shape.setPoint(5, sf::Vector2f(6.f, 0.f));
        shape.setPoint(6, sf::Vector2f(5.f, -3.f));
        shape.setPoint(7, sf::Vector2f(-4.f, -4.f));
        shape.setPoint(8, sf::Vector2f(-4.f, -4.f));
        shape.setPoint(9, sf::Vector2f(-5.f, -6.f));
        shape.setPoint(10, sf::Vector2f(3.f, -10.f));

        shape.setFillColor(sf::Color(50, 0, 0)); 
        shape.setOutlineThickness(2.0f);
        shape.setOutlineColor(sf::Color::Red); 
        shape.setOrigin(sf::Vector2f(0.f, 0.f));
    }

    void update(float deltaTime) override {
        if (!isActive) return;

        if (x < 0.0f) x = 8000.0f;
        if (x > 8000.0f) x = 0.0f;
        if (y < 0.0f) y = 8000.0f;
        if (y > 8000.0f) y = 0.0f;

        shape.setPosition(sf::Vector2f(x, y));
        shape.setRotation(sf::degrees(angle));
    }
    void resetFireFlag() {
        justFired = false;
    }

    void huntPlayer(float playerX, float playerY, float deltaTime, std::vector<Bullet>& bullets, bool playerIsActive) {
        if (!isActive || !playerIsActive) return;

        float dx = playerX - x;
        float dy = playerY - y;
        float dist = std::sqrt(dx * dx + dy * dy);
        angle = std::atan2(dy, dx) * (180.f / 3.14159265f);

        if (dist > 400.0f) {
            float radians = angle * (3.14159265f / 180.0f);
            x += std::cos(radians) * speed * deltaTime;
            y += std::sin(radians) * speed * deltaTime;
        }

        shootCooldown -= deltaTime;
        if (shootCooldown <= 0.0f && dist < 1200.0f) {
            bullets.push_back(Bullet(x, y, angle, true));
            justFired = true;
            shootCooldown = 1.5f + (std::rand() % 100 / 100.0f); 
        }
    }

    bool getJustFired() const {
        return justFired;
    }

    void draw(sf::RenderWindow& window) override {
        if (!isActive) return;
        window.draw(shape);
        
        if (health < MAX_HEALTH) {
            sf::RectangleShape hpBg(sf::Vector2f(30.f, 4.f));
            hpBg.setPosition(sf::Vector2f(x - 15.f, y - 25.f));
            hpBg.setFillColor(sf::Color::Red);
            
            sf::RectangleShape hpFg(sf::Vector2f(30.f * (health / MAX_HEALTH), 4.f));
            hpFg.setPosition(sf::Vector2f(x - 15.f, y - 25.f));
            hpFg.setFillColor(sf::Color::Green);
            
            window.draw(hpBg);
            window.draw(hpFg);
        }
    }

    void drawRadar(sf::RenderWindow& window) {
        if (!isActive) return;
        
        sf::RectangleShape blip(sf::Vector2f(100.0f, 100.0f)); 
        blip.setPosition(sf::Vector2f(x, y));
        blip.setOrigin(sf::Vector2f(50.0f, 50.0f));
        blip.setFillColor(sf::Color::Red); 
        window.draw(blip);
    }

    bool takeDamage(float amount) {
        health -= amount;
        if (health <= 0.0f) {
            isActive = false;
            return true; 
        }
        return false;
    }
};

class HealthDrop : public Entity {
public:
    float velocityX, velocityY;
    float lifespan = 15.0f; // Disappears after 15 seconds
    sf::RectangleShape box;
    sf::RectangleShape crossVertical;
    sf::RectangleShape crossHorizontal;

    HealthDrop(float startX, float startY) {
        x = startX;
        y = startY;

        // Give it a slow, random drift through space
        float angle = (std::rand() % 360) * (3.14159265f / 180.0f);
        float speed = 20.0f + (std::rand() % 30); 
        velocityX = std::cos(angle) * speed;
        velocityY = std::sin(angle) * speed;

        // Dark green box
        box.setSize(sf::Vector2f(20.0f, 20.0f));
        box.setOrigin(sf::Vector2f(10.0f, 10.0f));
        box.setFillColor(sf::Color(0, 50, 0)); 
        box.setOutlineThickness(2.0f);
        box.setOutlineColor(sf::Color::Green);

        // Medical Cross (Horizontal)
        crossHorizontal.setSize(sf::Vector2f(14.0f, 4.0f));
        crossHorizontal.setOrigin(sf::Vector2f(7.0f, 2.0f));
        crossHorizontal.setFillColor(sf::Color::Green);

        // Medical Cross (Vertical)
        crossVertical.setSize(sf::Vector2f(4.0f, 14.0f));
        crossVertical.setOrigin(sf::Vector2f(2.0f, 7.0f));
        crossVertical.setFillColor(sf::Color::Green);
    }

    void update(float deltaTime) override {
        if (!isActive) return;

        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
        lifespan -= deltaTime;

        if (lifespan <= 0.0f) isActive = false;

        // World Wrapping
        if (x < 0.0f) x = 8000.0f;
        if (x > 8000.0f) x = 0.0f;
        if (y < 0.0f) y = 8000.0f;
        if (y > 8000.0f) y = 0.0f;

        // Make it blink rapidly when it is about to despawn (last 3 seconds)
        if (lifespan < 3.0f) {
            if (static_cast<int>(lifespan * 10) % 2 == 0) {
                box.setOutlineColor(sf::Color::Transparent);
                crossHorizontal.setFillColor(sf::Color::Transparent);
                crossVertical.setFillColor(sf::Color::Transparent);
            } else {
                box.setOutlineColor(sf::Color::Green);
                crossHorizontal.setFillColor(sf::Color::Green);
                crossVertical.setFillColor(sf::Color::Green);
            }
        }

        // Apply coordinates
        box.setPosition(sf::Vector2f(x, y));
        crossHorizontal.setPosition(sf::Vector2f(x, y));
        crossVertical.setPosition(sf::Vector2f(x, y));
    }

    void draw(sf::RenderWindow& window) override {
        if (!isActive) return;
        window.draw(box);
        window.draw(crossHorizontal);
        window.draw(crossVertical);
    }

    // Draw a green square on the radar so the player can hunt for it!
    void drawRadar(sf::RenderWindow& window) {
        if (!isActive) return;
        sf::RectangleShape blip(sf::Vector2f(80.0f, 80.0f)); 
        blip.setPosition(sf::Vector2f(x, y));
        blip.setOrigin(sf::Vector2f(40.0f, 40.0f));
        blip.setFillColor(sf::Color::Green); 
        window.draw(blip);
    }
};

class SpareCoreDrop : public Entity {
public:
    float velocityX, velocityY;
    float lifespan = 15.0f;
    sf::CircleShape coreShape;

    SpareCoreDrop(float startX, float startY) {
        x = startX;
        y = startY;

        float angle = (std::rand() % 360) * (3.14159265f / 180.0f);
        float speed = 20.0f + (std::rand() % 30); 
        velocityX = std::cos(angle) * speed;
        velocityY = std::sin(angle) * speed;

        // A bright glowing hexagon representing the reactor core
        coreShape.setRadius(12.0f);
        coreShape.setPointCount(6);
        coreShape.setOrigin(sf::Vector2f(12.0f, 12.0f));
        coreShape.setFillColor(sf::Color(0, 255, 255)); // Cyan
        coreShape.setOutlineThickness(2.0f);
        coreShape.setOutlineColor(sf::Color::White);
    }

    void update(float deltaTime) override {
        if (!isActive) return;
        x += velocityX * deltaTime;
        y += velocityY * deltaTime;
        lifespan -= deltaTime;
        if (lifespan <= 0.0f) isActive = false;

        if (x < 0.0f) x = 8000.0f; if (x > 8000.0f) x = 0.0f;
        if (y < 0.0f) y = 8000.0f; if (y > 8000.0f) y = 0.0f;

        // Pulse effect
        float scale = 1.0f + std::sin(lifespan * 10.0f) * 0.2f;
        coreShape.setScale(sf::Vector2f(scale, scale));
        coreShape.setPosition(sf::Vector2f(x, y));
    }

    void draw(sf::RenderWindow& window) override { if (isActive) window.draw(coreShape); }
    
    void drawRadar(sf::RenderWindow& window) {
        if (!isActive) return;
        sf::RectangleShape blip(sf::Vector2f(80.0f, 80.0f)); 
        blip.setPosition(sf::Vector2f(x, y));
        blip.setOrigin(sf::Vector2f(40.0f, 40.0f));
        blip.setFillColor(sf::Color::Cyan); 
        window.draw(blip);
    }
};

class CoreBomb : public Entity {
public:
    float timer = 3.0f; // Fuse
    float explosionTimer = 0.3f; // The visual blast lasts 0.3 seconds
    float maxRadius;
    bool hasDetonated = false;
    bool damageDealt = false; // NEW: Ensures we only apply damage on the first frame of the explosion
    
    sf::CircleShape shape;
    sf::CircleShape blastWave; // NEW: The expanding shockwave visual

    CoreBomb(float startX, float startY, float heatLevel) {
        x = startX;
        y = startY;
        maxRadius = heatLevel * 8.0f; 
        
        // The physical bomb
        shape.setRadius(15.0f);
        shape.setOrigin(sf::Vector2f(15.0f, 15.0f));
        shape.setFillColor(sf::Color::White);
        shape.setOutlineThickness(4.0f);
        shape.setOutlineColor(sf::Color::Cyan);

        // The shockwave (starts invisible at size 0)
        blastWave.setFillColor(sf::Color(0, 255, 255, 150)); // Semi-transparent Cyan
        blastWave.setRadius(0.0f);
    }

    void update(float deltaTime) override {
        if (!isActive) return;
        
        if (!hasDetonated) {
            timer -= deltaTime;
            if (timer <= 0.0f) {
                hasDetonated = true; // Trigger the explosion!
            } else {
                float pulseSpeed = 10.0f + ((1.5f - timer) * 20.0f);
                float scale = 1.0f + std::sin(timer * pulseSpeed) * 0.5f;
                shape.setScale(sf::Vector2f(scale, scale));
                
                if (timer < 0.5f) {
                    shape.setFillColor(sf::Color::Red);
                    shape.setOutlineColor(sf::Color::Yellow);
                }
            }
            shape.setPosition(sf::Vector2f(x, y));
            
        } else {
            // --- NEW: THE EXPLOSION ANIMATION ---
            explosionTimer -= deltaTime;
            if (explosionTimer <= 0.0f) {
                isActive = false; // Delete the bomb after the animation finishes
            } else {
                // Expand rapidly from 0 to maxRadius
                float progress = 1.0f - (explosionTimer / 0.3f);
                float currentRadius = maxRadius * progress;
                
                blastWave.setRadius(currentRadius);
                blastWave.setOrigin(sf::Vector2f(currentRadius, currentRadius));
                blastWave.setPosition(sf::Vector2f(x, y));
                
                // Fade out smoothly as it expands
                sf::Color c = blastWave.getFillColor();
                c.a = static_cast<std::uint8_t>(150 * (1.0f - progress));
                blastWave.setFillColor(c);
            }
        }
    }

    void draw(sf::RenderWindow& window) override { 
        if (!isActive) return;
        
        // Draw the bomb before detonation, draw the shockwave after!
        if (!hasDetonated) {
            window.draw(shape); 
        } else {
            window.draw(blastWave);
        }
    }
};

class Ship : public Entity {
private:
    float reactorTemp = 14.0f; 
    float MAX_TEMP = 110.0f;
    float health = 100.0f; 
    float MAX_HEALTH = 100.0f;
    float turnSpeed = 2.5f;
    sf::ConvexShape shape;
    sf::ConvexShape leftflameShape; 
    sf::ConvexShape rightflameShape; 
    sf::CircleShape leftFlameReverse; 
    sf::CircleShape rightFlameReverse; 
    sf::ConvexShape battleWing; 
    sf::ConvexShape boostWing; 
    sf::CircleShape idleFlameRight; 
    sf::CircleShape idleFlameLeft; 
    sf::ConvexShape shockwaveShape; 
    sf::ConvexShape cockpit; 
    sf::ConvexShape leftTailAccent; 
    sf::ConvexShape rightTailAccent;
    sf::ConvexShape leftbattleAccent;
    sf::ConvexShape rightbattleAccent;
    sf::ConvexShape leftboostAccent;
    sf::ConvexShape rightboostAccent;
    sf::CircleShape reactorCore;
    sf::CircleShape shieldShape;
    int spareCores = 1;
    bool isShieldActive = false;
    bool isSupersonic = false;      

    float angle = 0.0f;
    float angularVelocity = 0.0f; 
    float rotationAcceleration = 350.0f; 
    float rotationFriction = 0.95f;      
    float velocityX = 0.0f;  
    float velocityY = 0.0f;  
    bool isBoosting = false; 
    bool isReversing = false; 
    bool isThrusting = false; 

public:
    Ship() {
        x = 400.0f; 
        y = 300.0f;

        shape.setPointCount(15);
        shape.setPoint(0, sf::Vector2f(15.f, 0.f));   
        shape.setPoint(1, sf::Vector2f(6.f, 4.f)); 
        shape.setPoint(2, sf::Vector2f(0.f, 5.f)); 
        shape.setPoint(3, sf::Vector2f(-7.f, 8.f));
        shape.setPoint(4, sf::Vector2f(-10.f, 8.f));
        shape.setPoint(5, sf::Vector2f(-7.f, 5.f)); 
        shape.setPoint(6, sf::Vector2f(-7.f, 1.f));
        shape.setPoint(7, sf::Vector2f(-8.f, 1.f));   
        shape.setPoint(8, sf::Vector2f(-8.f, -1.f)); 
        shape.setPoint(9, sf::Vector2f(-7.f, -1.f));
        shape.setPoint(10, sf::Vector2f(-7.f, -5.f));   
        shape.setPoint(11, sf::Vector2f(-10.f,-8.f)); 
        shape.setPoint(12, sf::Vector2f(-7.f,-8.f));
        shape.setPoint(13, sf::Vector2f(0.f,-5.f));   
        shape.setPoint(14, sf::Vector2f(6.f,-4.f));   
        
        shape.setFillColor(sf::Color::White);
        shape.setOutlineThickness(2.0f);
        shape.setOutlineColor(sf::Color::White); 
        shape.setOrigin(sf::Vector2f(0.f, 0.f));

        leftTailAccent.setPointCount(4);
        leftTailAccent.setPoint(0, sf::Vector2f(-7.f, 7.f));
        leftTailAccent.setPoint(1, sf::Vector2f(-10.f, 7.f));
        leftTailAccent.setPoint(2, sf::Vector2f(-10.f, 9.f));
        leftTailAccent.setPoint(3, sf::Vector2f(-7.f, 9.f));
        leftTailAccent.setFillColor(sf::Color::Blue);
        leftTailAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        rightTailAccent.setPointCount(4);
        rightTailAccent.setPoint(0, sf::Vector2f(-7.f, -7.f));
        rightTailAccent.setPoint(1, sf::Vector2f(-10.f, -7.f));
        rightTailAccent.setPoint(2, sf::Vector2f(-10.f, -9.f));
        rightTailAccent.setPoint(3, sf::Vector2f(-7.f, -9.f));
        rightTailAccent.setFillColor(sf::Color::Blue);
        rightTailAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        leftboostAccent.setPointCount(4);
        leftboostAccent.setPoint(0, sf::Vector2f(-3.f, 11.f));
        leftboostAccent.setPoint(1, sf::Vector2f(-6.f, 9.f));
        leftboostAccent.setPoint(2, sf::Vector2f(-7.f, 9.f));
        leftboostAccent.setPoint(3, sf::Vector2f(-3.f, 10.f));
        leftboostAccent.setFillColor(sf::Color::Blue);
        leftboostAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        rightboostAccent.setPointCount(4);
        rightboostAccent.setPoint(0, sf::Vector2f(-3.f, -11.f));
        rightboostAccent.setPoint(1, sf::Vector2f(-6.f, -9.f));
        rightboostAccent.setPoint(2, sf::Vector2f(-6.f, -9.f));
        rightboostAccent.setPoint(3, sf::Vector2f(-3.f, -10.f));
        rightboostAccent.setFillColor(sf::Color::Blue);
        rightboostAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        rightbattleAccent.setPointCount(4);
        rightbattleAccent.setPoint(0, sf::Vector2f(0.f, -14.f));
        rightbattleAccent.setPoint(1, sf::Vector2f(-8.f, -14.f));
        rightbattleAccent.setPoint(2, sf::Vector2f(-8.f, -16.f));
        rightbattleAccent.setPoint(3, sf::Vector2f(0.f, -16.f));
        rightbattleAccent.setFillColor(sf::Color::Blue);
        rightbattleAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        leftbattleAccent.setPointCount(4);
        leftbattleAccent.setPoint(0, sf::Vector2f(0.f, 14.f));
        leftbattleAccent.setPoint(1, sf::Vector2f(-8.f, 14.f));
        leftbattleAccent.setPoint(2, sf::Vector2f(-8.f, 16.f));
        leftbattleAccent.setPoint(3, sf::Vector2f(0.f, 16.f));
        leftbattleAccent.setFillColor(sf::Color::Blue);
        leftbattleAccent.setOrigin(sf::Vector2f(0.f, 0.f));

        cockpit.setPointCount(4);
        cockpit.setPoint(0, sf::Vector2f(10.f, 0.f));   
        cockpit.setPoint(1, sf::Vector2f(6.f, 2.f)); 
        cockpit.setPoint(2, sf::Vector2f(4.f, 0.f)); 
        cockpit.setPoint(3, sf::Vector2f(6.f, -2.f));
            
        cockpit.setFillColor(sf::Color::Blue);
        cockpit.setOutlineThickness(2.0f);
        cockpit.setOutlineColor(sf::Color::Blue); 
        cockpit.setOrigin(sf::Vector2f(0.f, 0.f));

        reactorCore.setRadius(3.0f);
        reactorCore.setOrigin(sf::Vector2f(8.f, 3.f)); 
        reactorCore.setFillColor(sf::Color::Blue); 

        shieldShape.setRadius(35.0f); 
        shieldShape.setOrigin(sf::Vector2f(35.0f, 35.0f));
        shieldShape.setFillColor(sf::Color(63, 209, 102, 40)); // Semi-transparent Cyan
        shieldShape.setOutlineThickness(2.0f);
        shieldShape.setOutlineColor(sf::Color::Green);

        battleWing.setPointCount(16);
        battleWing.setPoint(0, sf::Vector2f(6.f, 4.f));   
        battleWing.setPoint(1, sf::Vector2f(5.f, 6.f)); 
        battleWing.setPoint(2, sf::Vector2f(6.f,  6.f));  
        battleWing.setPoint(3, sf::Vector2f(6.f,  8.f)); 
        battleWing.setPoint(4, sf::Vector2f(4.f,  8.f));   
        battleWing.setPoint(5, sf::Vector2f(0.f,  15.f)); 
        battleWing.setPoint(6, sf::Vector2f(-8.f,  15.f));   
        battleWing.setPoint(7, sf::Vector2f(0.f,  5.f)); 
        battleWing.setPoint(8, sf::Vector2f(0.f,  -5.f));   
        battleWing.setPoint(9, sf::Vector2f(-8.f,  -15.f)); 
        battleWing.setPoint(10, sf::Vector2f(0.f, -15.f));   
        battleWing.setPoint(11, sf::Vector2f(4.f, -8.f));
        battleWing.setPoint(12, sf::Vector2f(6.f, -8.f)); 
        battleWing.setPoint(13, sf::Vector2f(6.f, -6.f));   
        battleWing.setPoint(14, sf::Vector2f(5.f, -6.f)); 
        battleWing.setPoint(15, sf::Vector2f(6.f, -4.f));   
        
        battleWing.setFillColor(sf::Color::White);
        battleWing.setOutlineThickness(2.0f);
        battleWing.setOutlineColor(sf::Color::White); 
        battleWing.setOrigin(sf::Vector2f(0.f, 0.f)); 

        boostWing.setPointCount(8);
        boostWing.setPoint(0, sf::Vector2f(6.f, 4.f));   
        boostWing.setPoint(1, sf::Vector2f(-3.f, 11.f)); 
        boostWing.setPoint(2, sf::Vector2f(-6.f,  9.f));  
        boostWing.setPoint(3, sf::Vector2f(-1.f,  5.f)); 
        boostWing.setPoint(4, sf::Vector2f(-1.f,  -5.f));   
        boostWing.setPoint(5, sf::Vector2f(-6.f,  -9.f)); 
        boostWing.setPoint(6, sf::Vector2f(-3.f,  -11.f));   
        boostWing.setPoint(7, sf::Vector2f(6.f,  -4.f));  
        
        boostWing.setFillColor(sf::Color::White);
        boostWing.setOutlineThickness(2.0f);
        boostWing.setOutlineColor(sf::Color::White); 
        boostWing.setOrigin(sf::Vector2f(0.f, 0.f)); 

        leftflameShape.setPointCount(3);
        leftflameShape.setPoint(0, sf::Vector2f(-18.f, -4.f));
        leftflameShape.setPoint(1, sf::Vector2f(-18.f, -8.f));
        leftflameShape.setPoint(2, sf::Vector2f(-35.f, -6.f)); 
        leftflameShape.setFillColor(sf::Color::Transparent);
        leftflameShape.setOutlineThickness(2.0f);
        leftflameShape.setOutlineColor(sf::Color::Red);
        
        rightflameShape.setPointCount(3);
        rightflameShape.setPoint(0, sf::Vector2f(-18.f, 4.f));
        rightflameShape.setPoint(1, sf::Vector2f(-18.f, 8.f));
        rightflameShape.setPoint(2, sf::Vector2f(-35.f, 6.f)); 
        rightflameShape.setFillColor(sf::Color::Transparent);
        rightflameShape.setOutlineThickness(2.0f);
        rightflameShape.setOutlineColor(sf::Color::Red);

        idleFlameLeft.setRadius(2.0f);
        idleFlameLeft.setFillColor(sf::Color::Red);
        idleFlameLeft.setOrigin(sf::Vector2f(15.0f, -1.0f));

        idleFlameRight.setRadius(2.0f);
        idleFlameRight.setFillColor(sf::Color::Red);
        idleFlameRight.setOrigin(sf::Vector2f(15.0f, 5.0f));

        leftFlameReverse.setRadius(2.0f);
        leftFlameReverse.setFillColor(sf::Color::Red);
        leftFlameReverse.setOutlineColor(sf::Color::Red); 
        leftFlameReverse.setOrigin(sf::Vector2f(-11.f, 10.f));

        rightFlameReverse.setRadius(2.0f);
        rightFlameReverse.setFillColor(sf::Color::Red);
        rightFlameReverse.setOutlineColor(sf::Color::Red); 
        rightFlameReverse.setOrigin(sf::Vector2f(-11.f, -8.f));

        shockwaveShape.setPointCount(4);
        shockwaveShape.setPoint(0, sf::Vector2f(45.f, 0.f));   
        shockwaveShape.setPoint(1, sf::Vector2f(20.f, 17.f)); 
        shockwaveShape.setPoint(2, sf::Vector2f(45.f, 0.f));
        shockwaveShape.setPoint(3, sf::Vector2f(20.f, -17.f)); 

        shockwaveShape.setFillColor(sf::Color::Transparent);
        shockwaveShape.setOutlineThickness(3.0f);
        shockwaveShape.setOutlineColor(sf::Color::Cyan); 
        shockwaveShape.setOrigin(sf::Vector2f(15.f, 0.f));
    }

    bool getIsShieldActive() const {
        return isShieldActive;
    }
    
    void addHeat(float amount) {
        reactorTemp += amount;
        if (reactorTemp > MAX_TEMP) reactorTemp = MAX_TEMP;
    }

    void update(float deltaTime) override {
        if (!isActive) return; 

        isBoosting = false;
        isReversing = false; 
        isThrusting = false; 

        /*if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            angularVelocity -= rotationAcceleration * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            angularVelocity += rotationAcceleration * deltaTime;
        }*/

        angularVelocity *= rotationFriction;
        angle += angularVelocity * deltaTime;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            isThrusting = true;
             
            float currentThrust = 500.0f; 
            
            // CHANGED: You can only boost if the shield is OFF
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && !isShieldActive) {
                currentThrust = 1300.0f; 
                isBoosting = true; 
            }

            // Apply thrust to velocity
            float radians = angle * (3.14159265f / 180.0f);
            velocityX += std::cos(radians) * currentThrust * deltaTime;
            velocityY += std::sin(radians) * currentThrust * deltaTime;
        }

        if (isBoosting) {
            reactorTemp += 7.0f * deltaTime; 
        } else if (reactorTemp > 14.0f) {
            reactorTemp -= 2.0f * deltaTime; 
        }
        
        if (reactorTemp < 0.0f) reactorTemp = 0.0f;
        if (reactorTemp > MAX_TEMP) reactorTemp = MAX_TEMP;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            float brakeThrust = -150.0f; 
            float radians = angle * (3.14159265f / 180.0f);
            velocityX += std::cos(radians) * brakeThrust * deltaTime;
            velocityY += std::sin(radians) * brakeThrust * deltaTime;
            isReversing = true; 
        }
        // Add this near the top of update()
        isShieldActive = sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);

        // Add this near the bottom of update() with the other setPosition calls
        shieldShape.setPosition(sf::Vector2f(x, y));
        
        velocityX *= 0.98f;
        velocityY *= 0.98f;
        
        float currentSpeed = std::sqrt((velocityX * velocityX) + (velocityY * velocityY));
        isSupersonic = (currentSpeed > 800.0f);

        shockwaveShape.setPosition(sf::Vector2f(x, y));
        shockwaveShape.setRotation(sf::degrees(angle));

        x += velocityX * deltaTime;
        y += velocityY * deltaTime;

        if (x < 0.0f) x = 8000.0f;
        if (x > 8000.0f) x = 0.0f;
        if (y < 0.0f) y = 8000.0f;
        if (y > 8000.0f) y = 0.0f;

        shape.setPosition(sf::Vector2f(x, y));
        shape.setRotation(sf::degrees(angle));
        
        battleWing.setPosition(sf::Vector2f(x, y));
        battleWing.setRotation(sf::degrees(angle));

        idleFlameLeft.setPosition(sf::Vector2f(x, y));
        idleFlameLeft.setRotation(sf::degrees(angle));
        
        idleFlameRight.setPosition(sf::Vector2f(x, y));
        idleFlameRight.setRotation(sf::degrees(angle));

        cockpit.setPosition(sf::Vector2f(x, y));
        cockpit.setRotation(sf::degrees(angle));

        leftTailAccent.setPosition(sf::Vector2f(x, y));
        leftTailAccent.setRotation(sf::degrees(angle));

        rightTailAccent.setPosition(sf::Vector2f(x, y));
        rightTailAccent.setRotation(sf::degrees(angle));

        leftboostAccent.setPosition(sf::Vector2f(x, y));
        leftboostAccent.setRotation(sf::degrees(angle));
        
        rightboostAccent.setPosition(sf::Vector2f(x, y));
        rightboostAccent.setRotation(sf::degrees(angle));

        reactorCore.setPosition(sf::Vector2f(x, y));
        reactorCore.setRotation(sf::degrees(angle));

        leftbattleAccent.setPosition(sf::Vector2f(x, y));
        leftbattleAccent.setRotation(sf::degrees(angle));

        rightbattleAccent.setPosition(sf::Vector2f(x, y));
        rightbattleAccent.setRotation(sf::degrees(angle));

        boostWing.setPosition(sf::Vector2f(x, y));
        boostWing.setRotation(sf::degrees(angle));
        
        leftflameShape.setPosition(sf::Vector2f(x, y));
        leftflameShape.setRotation(sf::degrees(angle));
        
        rightflameShape.setPosition(sf::Vector2f(x, y));
        rightflameShape.setRotation(sf::degrees(angle));
        
        leftFlameReverse.setPosition(sf::Vector2f(x, y));
        leftFlameReverse.setRotation(sf::degrees(angle));
        
        rightFlameReverse.setPosition(sf::Vector2f(x, y));
        rightFlameReverse.setRotation(sf::degrees(angle));

        shockwaveShape.setPosition(sf::Vector2f(x, y));
        shockwaveShape.setRotation(sf::degrees(angle));
    }
    void aimAt(sf::Vector2f mouseWorldPos, float deltaTime) {
        float dx = mouseWorldPos.x - x;
        float dy = mouseWorldPos.y - y;
        float targetAngle = std::atan2(dy, dx) * (180.f / 3.14159265f);

        // Normalize the difference to ensure the ship takes the shortest turn path
        float diff = targetAngle - angle;
        while (diff <= -180.f) diff += 360.f;
        while (diff > 180.f) diff -= 360.f;

        // Smoothly rotate toward target
        angle += diff * turnSpeed * deltaTime;
    }
    void resetPosition() {
        x = 4000.0f; 
        y = 4000.0f;
        velocityX = 0.0f;
        velocityY = 0.0f;
        reactorTemp = 14.0f; 
        spareCores = 1;
        health = MAX_HEALTH; 
        isActive = true; 
    }

    void heal(float amount) {
        health += amount;
        if (health > MAX_HEALTH) health = MAX_HEALTH;
    }
    void draw(sf::RenderWindow& window) override {
        if (!isActive) return;

        if (isBoosting) {
            window.draw(boostWing); 
            window.draw(leftflameShape);
            window.draw(rightflameShape);
            window.draw(leftboostAccent);
            window.draw(rightboostAccent);
        } else {
            
            window.draw(battleWing);
            window.draw(leftbattleAccent);
            window.draw(rightbattleAccent);
            
            if (isThrusting) {
                window.draw(idleFlameLeft); 
                window.draw(idleFlameRight);
                
            }
        }
        if (isSupersonic) {
            window.draw(shockwaveShape);
        }
        
        if (isReversing) {
            window.draw(leftFlameReverse);
            window.draw(rightFlameReverse);
        }
        
        window.draw(shape);
        window.draw(cockpit); 
        window.draw(leftTailAccent); 
        window.draw(rightTailAccent); 
        
        sf::Color glowColor = sf::Color::Blue;
        
        if (reactorTemp > 20.0f) {
            if (reactorTemp < 60.0f) {
                float alphaRatio = (reactorTemp - 20.0f) / 40.0f;
                glowColor = sf::Color(255, 150, 0, static_cast<std::uint8_t>(255 * alphaRatio));
            } else {
                float shiftRatio = (reactorTemp - 60.0f) / 40.0f;
                if (shiftRatio > 1.0f) shiftRatio = 1.0f; 
                
                std::uint8_t greenValue = static_cast<std::uint8_t>(150 - (150 * shiftRatio));
                glowColor = sf::Color(255, greenValue, 0, 255);
            }
        }
        
        reactorCore.setFillColor(glowColor);
        window.draw(reactorCore); 
        if (isShieldActive) {
            window.draw(shieldShape);
        }
    }
    
    void drawRadar(sf::RenderWindow& window) {
        sf::RectangleShape blip(sf::Vector2f(100.0f, 100.0f)); 
        blip.setPosition(sf::Vector2f(x, y));
        blip.setOrigin(sf::Vector2f(50.0f, 50.0f));
        blip.setFillColor(sf::Color::Cyan); 
        window.draw(blip);
    }
    
    float getAimAngle(sf::Vector2f mouseWorldPos) {
        return angle;
        /*float dx = mouseWorldPos.x - x;
        float dy = mouseWorldPos.y - y;
        float targetAngle = std::atan2(dy, dx) * (180.f / 3.14159265f);
        
        float diff = targetAngle - angle;
        
        while (diff <= -180.f) diff += 360.f;
        while (diff > 180.f) diff -= 360.f;
        
        float maxCone = 45.0f;
        if (diff > maxCone) targetAngle = angle + maxCone;
        if (diff < -maxCone) targetAngle = angle - maxCone;
        
        return targetAngle;*/
    }
    
    sf::Vector2f getGunPosition(bool isLeft) {
        float radians = angle * (3.14159265f / 180.0f);
        
        float forwardOffset = 5.0f;  
        float sideOffset = 12.0f;    

        float perpendicularRadians = radians + (isLeft ? -1.570796f : 1.570796f);

        float spawnX = x + (std::cos(radians) * forwardOffset) + (std::cos(perpendicularRadians) * sideOffset);
        float spawnY = y + (std::sin(radians) * forwardOffset) + (std::sin(perpendicularRadians) * sideOffset);

        return sf::Vector2f(spawnX, spawnY);
    }
    
    bool getIsBoosting() const {
        return isBoosting;
    }
    bool getIsThrusting() const {
        return isThrusting;
    }
    
    float getReactorTemp() const {
        return reactorTemp;
    }
    
    void takeDamage(float amount) {
        health -= amount;
        if (health < 0.0f) health = 0.0f;
    }

    float getHealth() const {
        return health;
    }
    int getSpareCores() const { return spareCores; }
    
    void addSpareCore() { spareCores++; }
    
    void useSpareCore() { 
        spareCores--; 
        reactorTemp = 14.0f; // Instantly cools the ship down!
    }
};

// --- NEW: The State Machine Tracker ---
enum class GameState {
    MENU,
    PLAYING,
    GAMEOVER
};

class Game {
private:

    sf::RenderWindow window;
    sf::View camera; 
    sf::View radarView;
    sf::RectangleShape radarBackground;
    sf::RectangleShape crosshairHorizontal;
    sf::RectangleShape crosshairVertical;
    sf::CircleShape crosshairCenter;
    sf::RectangleShape worldBorder;
    sf::VertexArray stars;

    sf::Font uiFont;
    sf::Text healthLabel;
    sf::Text tempLabel;
    sf::Text scoreLabel;
    sf::Text victoryLabel; 
    
    // --- NEW: Menu & Game Over Text ---
    sf::Text titleLabel;
    sf::Text startPromptLabel;
    sf::Text gameOverLabel;
    sf::Text finalScoreLabel;
    sf::Text restartPromptLabel;
    sf::Text instructionLabel1;
    sf::Text instructionLabel2;
    sf::Text instructionLabel3;
    sf::Text instructionLabel4;
    sf::Text instructionLabel5;
    sf::Text instructionLabel6;
    sf::Text coreLabel;


    sf::SoundBuffer shootBuffer;
    sf::SoundBuffer explosionBuffer;
    sf::SoundBuffer bulletHitBuffer;
    sf::SoundBuffer impactBuffer;
    sf::SoundBuffer deflectBuffer;
    sf::SoundBuffer idleBuffer;
    sf::SoundBuffer thrustBuffer; // Engine
    sf::SoundBuffer boostBuffer;  // Engine
    sf::SoundBuffer coreExplosionBuffer; 
    sf::SoundBuffer rayBuffer; 

    sf::Sound coreExplosionSound; // NEW: Core Drop Sound
    sf::Sound raySound;           // NEW: Ray Sound
    sf::Sound shootSound;
    sf::Sound explosionSound;
    sf::Sound bulletHitSound;
    sf::Sound impactSound;
    sf::Sound deflectSound;
    sf::Sound idleSound;
    sf::Sound thrustSound; // Engine
    sf::Sound boostSound;  // Engine


    Ship player;
    sf::Clock frameClock;
    
    std::vector<Bullet> bullets;
    float shootCooldown = 0.0f; 
    bool fireNextFromLeft = true; 
    
    std::vector<Asteroid> asteroids;
    std::vector<EnemyShip> enemies;
    std::vector<Particle> particles;
    std::vector<HealthDrop> healthDrops;
    float respawnTimer = 0.0f; 
    int score = 0;
    std::vector<SpareCoreDrop> coreDrops; // NEW: Drops
    std::vector<CoreBomb> bombs;          // NEW: Active Bombs
    float bombCooldown = 0.0f;

    // --- NEW: Track the current state ---
    GameState currentState = GameState::MENU;

    void spawnExplosion(float targetX, float targetY, sf::Color color, int amount) {
        for (int i = 0; i < amount; ++i) {
            particles.push_back(Particle(targetX, targetY, color));
            if (color == sf::Color::White) {
                bulletHitSound.play();
            }
            if (color == sf::Color::Yellow) {
                impactSound.play();
            }
            if (color == sf::Color::Green) {
                deflectSound.play();
            }
            if (color == sf::Color::Cyan) {
                coreExplosionSound.play();
            }
            else {
                explosionSound.play();
            }
        }
        
        // Prevent the sound from instantly restarting 20 times if a bomb wipes out a group!
        //if (explosionSound.getStatus() != sf::Sound::Status::Playing) {
        //    explosionSound.play();
        //}
    }

    // --- NEW: Reset Function for restarting the game ---
    void resetGame() {
        thrustSound.stop();
        boostSound.stop();
        player.resetPosition();
        score = 0;
        respawnTimer = 0.0f;
        bullets.clear();
        particles.clear();
        asteroids.clear();
        enemies.clear();
        healthDrops.clear();
        coreDrops.clear();
        bombs.clear();

        // Spawn a fresh batch of hazards
        for (int i = 0; i < 50; i++) {
            float randX = static_cast<float>(std::rand() % 8000);
            float randY = static_cast<float>(std::rand() % 8000);
            asteroids.push_back(Asteroid(randX, randY));
        }
        for (int i = 0; i < 15; i++) {
            float randX = static_cast<float>(std::rand() % 8000);
            float randY = static_cast<float>(std::rand() % 8000);
            enemies.push_back(EnemyShip(randX, randY));
        }
    }

public:
    // Initialize all the text objects with the font
    // Initialize all the text objects with the font
    Game() : window(sf::VideoMode({2560, 1440}), "Spaceforce Defense"), 
             healthLabel(uiFont), tempLabel(uiFont), scoreLabel(uiFont), coreLabel(uiFont),
             titleLabel(uiFont), startPromptLabel(uiFont), victoryLabel(uiFont), gameOverLabel(uiFont), finalScoreLabel(uiFont), 
             shootSound(shootBuffer), explosionSound(explosionBuffer), bulletHitSound(bulletHitBuffer), coreExplosionSound(coreExplosionBuffer),
                raySound(rayBuffer), 
             impactSound(impactBuffer), deflectSound(deflectBuffer), idleSound(idleBuffer), 
             thrustSound(thrustBuffer), boostSound(boostBuffer), 
             restartPromptLabel(uiFont), instructionLabel1(uiFont), instructionLabel2(uiFont), 
             instructionLabel3(uiFont), instructionLabel4(uiFont), instructionLabel5(uiFont), instructionLabel6(uiFont) {

        window.setFramerateLimit(60); 
        window.setMouseCursorVisible(false); 
        
        // Setup Crosshairs
        crosshairHorizontal.setSize(sf::Vector2f(22.0f, 2.0f));
        crosshairHorizontal.setOrigin(sf::Vector2f(10.0f, 1.0f)); 
        crosshairHorizontal.setFillColor(sf::Color::Red);
        
        crosshairVertical.setSize(sf::Vector2f(2.0f, 22.0f));
        crosshairVertical.setOrigin(sf::Vector2f(1.0f, 10.0f)); 
        crosshairVertical.setFillColor(sf::Color::Red); 

        crosshairCenter.setRadius(10.0f);
        crosshairCenter.setOrigin(sf::Vector2f(10.0f, 10.0f));
        crosshairCenter.setOutlineThickness(2.0f);
        crosshairCenter.setOutlineColor(sf::Color::Red);
        crosshairCenter.setFillColor(sf::Color::Transparent);

        // Initialize with your other text setups:
        coreLabel.setFont(uiFont);
        coreLabel.setCharacterSize(22);
        coreLabel.setFillColor(sf::Color::Cyan);
        coreLabel.setPosition(sf::Vector2f(2300.0f, 70.0f));

        // Add to your instruction labels:
        instructionLabel6.setCharacterSize(30);
        instructionLabel6.setFillColor(sf::Color::Cyan);
        instructionLabel6.setString("Middle Click - Eject Core Bomb");
        instructionLabel6.setPosition(sf::Vector2f(1000.0f, 300.0f));
        
        // Setup Cameras
        camera.setSize(sf::Vector2f(2560.0f, 1440.0f));
        
        radarView.setCenter(sf::Vector2f(4000.0f, 4000.0f));
        radarView.setSize(sf::Vector2f(8000.0f, 8000.0f));
        radarView.setViewport(sf::FloatRect({0.82f, 0.02f}, {0.16f, 0.284f}));
        
        radarBackground.setSize(sf::Vector2f(8000.0f, 8000.0f));
        radarBackground.setFillColor(sf::Color(0, 50, 0, 150)); 
        radarBackground.setOutlineThickness(30.0f); 
        radarBackground.setOutlineColor(sf::Color::Green);

        worldBorder.setSize(sf::Vector2f(8000.0f, 8000.0f));
        worldBorder.setPosition(sf::Vector2f(0.0f, 0.0f));
        worldBorder.setFillColor(sf::Color::Transparent);
        worldBorder.setOutlineThickness(-10.0f); 
        worldBorder.setOutlineColor(sf::Color(50, 100, 255, 100));

        // Setup Starfield
        stars.setPrimitiveType(sf::PrimitiveType::Points);
        stars.resize(4000); 
        for (int i = 0; i < 4000; ++i) {
            float starX = static_cast<float>(std::rand() % 8000);
            float starY = static_cast<float>(std::rand() % 8000);
            stars[i].position = sf::Vector2f(starX, starY);

            std::uint8_t brightness = 100 + (std::rand() % 156);
            std::uint8_t blueTint = brightness + (std::rand() % 20); 
            if (blueTint > 255) blueTint = 255;
            stars[i].color = sf::Color(brightness, brightness, blueTint);
        }

        // Setup Fonts
        if (!uiFont.openFromFile("C:/Windows/Fonts/arial.ttf")) {
            std::cout << "Error loading font!" << std::endl;
        }

        // --- NEW: AUDIO SETUP ---
        if (!shootBuffer.loadFromFile("laser.wav")) {
            std::cout << "WARNING: Could not find laser.wav in the project folder!" << std::endl;
        } else {
            shootSound = sf::Sound(shootBuffer); // Re-bind the sound AFTER the data is loaded
            shootSound.setVolume(50.0f);
        }

        if (!thrustBuffer.loadFromFile("thrust.wav")) {
            std::cout << "WARNING: Could not find thrust.wav in the project folder!" << std::endl;
        } else {
            thrustSound = sf::Sound(thrustBuffer); 
            thrustSound.setVolume(40.0f);
            thrustSound.setLooping(true); // --- Loops continuously ---
        }

        if (!idleBuffer.loadFromFile("idle.wav")) {
            std::cout << "WARNING: Could not find idle.wav in the project folder!" << std::endl;
        } else {
            idleSound = sf::Sound(idleBuffer); 
            idleSound.setVolume(70.0f); // A low hum
            idleSound.setLooping(true); // --- NEW: Make sure it loops! ---
        }

        if (!boostBuffer.loadFromFile("boost.wav")) {
            std::cout << "WARNING: Could not find boost.wav in the project folder!" << std::endl;
        } else {
            boostSound = sf::Sound(boostBuffer); 
            boostSound.setVolume(70.0f);
            boostSound.setLooping(true);  // --- Loops continuously ---
        }
        
        if (!explosionBuffer.loadFromFile("boom.wav")) {
            std::cout << "WARNING: Could not find boom.wav in the project folder!" << std::endl;
        } else {
            explosionSound = sf::Sound(explosionBuffer); // Re-bind the sound AFTER the data is loaded
            explosionSound.setVolume(80.0f);
        }
        if (!impactBuffer.loadFromFile("impact.wav")) {
            std::cout << "WARNING: Could not find impact.wav in the project folder!" << std::endl;
        } else {
            impactSound = sf::Sound(impactBuffer); // Re-bind the sound AFTER the data is loaded
            impactSound.setVolume(80.0f);
        }
        if (!deflectBuffer.loadFromFile("deflect.wav")) {
            std::cout << "WARNING: Could not find deflect.wav in the project folder!" << std::endl;
        } else {
            deflectSound = sf::Sound(deflectBuffer); // Re-bind the sound AFTER the data is loaded
            deflectSound.setVolume(80.0f);
        }

        if (!bulletHitBuffer.loadFromFile("bullet_hit.wav")) {
            std::cout << "WARNING: Could not find bullet_hit.wav in the project folder!" << std::endl;
        } else {
            // CHANGED: Properly bind bulletHitSound instead of explosionSound
            bulletHitSound = sf::Sound(bulletHitBuffer); 
            bulletHitSound.setVolume(80.0f);
        }

        if (!rayBuffer.loadFromFile("ray.wav")) {
            std::cout << "WARNING: Could not find ray.wav in the project folder!" << std::endl;
        } else {
            // CHANGED: Properly bind raySound instead of explosionSound
            raySound = sf::Sound(rayBuffer); 
            raySound.setVolume(40.0f);
        }

        if (!coreExplosionBuffer.loadFromFile("coreExplosion.wav")) {
            std::cout << "WARNING: Could not find coreExplosion.wav in the project folder!" << std::endl;
        } else {
            coreExplosionSound = sf::Sound(coreExplosionBuffer);
            coreExplosionSound.setVolume(80.0f);
        }

        

        // HUD Labels
        healthLabel.setCharacterSize(16);
        healthLabel.setFillColor(sf::Color::White);
        healthLabel.setString("HULL INTEGRITY");

        tempLabel.setCharacterSize(16);
        tempLabel.setFillColor(sf::Color::White);
        tempLabel.setString("REACTOR TEMP");
        
        scoreLabel.setCharacterSize(28); 
        scoreLabel.setFillColor(sf::Color::White);
        scoreLabel.setPosition(sf::Vector2f(2300.0f, 30.0f));

        // Menu Labels
        titleLabel.setCharacterSize(120);
        titleLabel.setFillColor(sf::Color::Red);
        titleLabel.setString("SPACEFORCE DEFENSE");
        titleLabel.setPosition(sf::Vector2f(650.0f, 400.0f)); // Approximate Center

        startPromptLabel.setCharacterSize(40);
        startPromptLabel.setFillColor(sf::Color::Yellow);
        startPromptLabel.setString("PRESS ENTER TO START");
        startPromptLabel.setPosition(sf::Vector2f(1000.0f, 800.0f));

        instructionLabel1.setCharacterSize(30);
        instructionLabel1.setFillColor(sf::Color::White);
        instructionLabel1.setString("W - Move Forward");
        instructionLabel1.setPosition(sf::Vector2f(1100.0f, 100.0f));

        instructionLabel2.setCharacterSize(30);
        instructionLabel2.setFillColor(sf::Color::White);
        instructionLabel2.setString("Mouse to Aim and Rotate");
        instructionLabel2.setPosition(sf::Vector2f(1080.0f, 140.0f));

        instructionLabel3.setCharacterSize(30);
        instructionLabel3.setFillColor(sf::Color::White);
        instructionLabel3.setString("Left Click - Blasters | Right Click - Activate Shield");
        instructionLabel3.setPosition(sf::Vector2f(900.0f, 180.0f));

        instructionLabel4.setCharacterSize(30);
        instructionLabel4.setFillColor(sf::Color::White);
        instructionLabel4.setString("Middle Click - Eject Reactor Core Bomb (When Available)");
        instructionLabel4.setPosition(sf::Vector2f(900.0f, 220.0f));

        instructionLabel5.setCharacterSize(30);
        instructionLabel5.setFillColor(sf::Color::White);
        instructionLabel5.setString("Left Shift to Boost");
        instructionLabel5.setPosition(sf::Vector2f(1100.0f, 260.0f));

        // Game Over Labels
        gameOverLabel.setCharacterSize(120);
        gameOverLabel.setFillColor(sf::Color::Red);
        gameOverLabel.setString("GAME OVER");
        gameOverLabel.setPosition(sf::Vector2f(880.0f, 400.0f));

        victoryLabel.setCharacterSize(120);
        victoryLabel.setFillColor(sf::Color::Green);
        victoryLabel.setString("VICTORY!");
        victoryLabel.setPosition(sf::Vector2f(950.0f, 400.0f));

        finalScoreLabel.setCharacterSize(60);
        finalScoreLabel.setFillColor(sf::Color::White);
        finalScoreLabel.setPosition(sf::Vector2f(980.0f, 600.0f));

        restartPromptLabel.setCharacterSize(30);
        restartPromptLabel.setFillColor(sf::Color::Yellow);
        restartPromptLabel.setString("PRESS ENTER TO PLAY AGAIN");
        restartPromptLabel.setPosition(sf::Vector2f(1020.0f, 800.0f));


    }
    
    void run() {
        while (window.isOpen()) {
            float deltaTime = frameClock.restart().asSeconds();

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        window.close();
                    }
                    // --- NEW: State Machine Input ---
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        if (currentState == GameState::MENU || currentState == GameState::GAMEOVER) {
                            resetGame(); // Spawn everything fresh!
                            currentState = GameState::PLAYING; // Start the game!
                        }
                    }
                }
            }

            // ==========================================
            // LOGIC UPDATES (Only when playing!)
            // ==========================================
            if (currentState == GameState::PLAYING) {
                
                // 1. Update Player

                if (player.isActive) {
                    // Convert screen pixels to game world coordinates
                    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                    sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos, camera);
                    
                    // Force the ship to look at the mouse
                    player.aimAt(worldPos, deltaTime);
                }
                player.update(deltaTime); 
                camera.setCenter(sf::Vector2f(player.x, player.y));
                
                // --- NEW: ENGINE AUDIO MANAGEMENT ---
                if (player.isActive) {
                    if (player.getIsBoosting()) {
                        if (boostSound.getStatus() != sf::Sound::Status::Playing) boostSound.play();
                        if (thrustSound.getStatus() == sf::Sound::Status::Playing) thrustSound.stop();
                        if (idleSound.getStatus() == sf::Sound::Status::Playing) idleSound.stop();
                    } else if (player.getIsThrusting()) {
                        if (thrustSound.getStatus() != sf::Sound::Status::Playing) thrustSound.play();
                        if (boostSound.getStatus() == sf::Sound::Status::Playing) boostSound.stop();
                        if (idleSound.getStatus() == sf::Sound::Status::Playing) idleSound.stop();
                    } else {
                        // Coasting in space: cut thrusters, play idle hum
                        if (thrustSound.getStatus() == sf::Sound::Status::Playing) thrustSound.stop();
                        if (boostSound.getStatus() == sf::Sound::Status::Playing) boostSound.stop();
                        if (idleSound.getStatus() != sf::Sound::Status::Playing) idleSound.play();
                    }
                } else {
                    // Ship destroyed: cut all engines
                    if (thrustSound.getStatus() == sf::Sound::Status::Playing) thrustSound.stop();
                    if (boostSound.getStatus() == sf::Sound::Status::Playing) boostSound.stop();
                    if (idleSound.getStatus() == sf::Sound::Status::Playing) idleSound.stop();
                }
                
                // 2. Check for Overheat Death
                if (player.isActive && player.getReactorTemp() >= 100.0f) {
                    spawnExplosion(player.x, player.y, sf::Color::Cyan, 50);
                    player.isActive = false; 
                    respawnTimer = 2.0f;     
                }

                // 3. Update Entities
                for (auto& ast : asteroids) ast.update(deltaTime);

                for (auto& enemy : enemies) {
                    if (enemy.getJustFired()) {
                        raySound.play();
                        enemy.resetFireFlag(); // Reset the flag
                     }
                    enemy.huntPlayer(player.x, player.y, deltaTime, bullets, player.isActive);
                    enemy.update(deltaTime);
                }
                if (bombCooldown > 0.0f) bombCooldown -= deltaTime;
                
                if (player.isActive && sf::Mouse::isButtonPressed(sf::Mouse::Button::Middle) && bombCooldown <= 0.0f) {
                    if (player.getSpareCores() > 0) {
                        // Drop the bomb with the current heat level
                        bombs.push_back(CoreBomb(player.x, player.y, player.getReactorTemp()));
                        player.useSpareCore(); // Subtracts 1 and resets heat to 14.0!
                        bombCooldown = 1.0f;
                    }
                }
                // 4. Handle Shooting
                if (shootCooldown > 0.0f) shootCooldown -= deltaTime;

                if (player.isActive && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && shootCooldown <= 0.0f && !player.getIsBoosting() && !player.getIsShieldActive()) {
                    
                    // --- RESTORED AIM MATH ---
                    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                    sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos, camera);
                    float firingAngle = player.getAimAngle(worldPos);
                    
                    sf::Vector2f spawnPos = player.getGunPosition(fireNextFromLeft);
                    bullets.push_back(Bullet(spawnPos.x, spawnPos.y, firingAngle));
                    
                    shootSound.play(); // Play the laser sound!
                    
                    fireNextFromLeft = !fireNextFromLeft; 
                    shootCooldown = 0.15f; 
                }

                for (auto& bullet : bullets) bullet.update(deltaTime);
                for (auto& bomb : bombs) bomb.update(deltaTime);
                // 5. Collisions
                // A. Asteroid vs. Asteroid
                for (size_t i = 0; i < asteroids.size(); ++i) {
                    for (size_t j = i + 1; j < asteroids.size(); ++j) {
                        float dx = asteroids[j].x - asteroids[i].x;
                        float dy = asteroids[j].y - asteroids[i].y;
                        float dist = std::sqrt(dx * dx + dy * dy);
                        float minRequisiteDist = asteroids[i].radius + asteroids[j].radius;

                        if (dist < minRequisiteDist && dist > 0.0f) {
                            float overlap = minRequisiteDist - dist;
                            float nx = dx / dist;
                            float ny = dy / dist;
                            
                            asteroids[i].x -= nx * (overlap * 0.5f);
                            asteroids[i].y -= ny * (overlap * 0.5f);
                            asteroids[j].x += nx * (overlap * 0.5f);
                            asteroids[j].y += ny * (overlap * 0.5f);
                            
                            std::swap(asteroids[i].velocityX, asteroids[j].velocityX);
                            std::swap(asteroids[i].velocityY, asteroids[j].velocityY);
                        }
                    }
                }

                // B. Bullet vs. Asteroid
                for (auto& ast : asteroids) {
                    if (!ast.isActive) continue;
                    for (auto& bullet : bullets) {
                        if (bullet.lifespan <= 0.0f) continue;

                        float dx = ast.x - bullet.x;
                        float dy = ast.y - bullet.y;
                        if (std::sqrt(dx * dx + dy * dy) < ast.radius + 10.0f) {
                            ast.isActive = false;   
                            bullet.lifespan = 0.0f; 
                            spawnExplosion(ast.x, ast.y, sf::Color::Red, 15);
                            score += 10; 
                        }
                    }
                }

                // C. Ship vs. Asteroid
                if (player.isActive) { 
                    for (auto& ast : asteroids) {
                        if (!ast.isActive) continue; 
                        float dx = ast.x - player.x;
                        float dy = ast.y - player.y;
                        if (std::sqrt(dx * dx + dy * dy) < ast.radius + 15.0f) {
                            player.takeDamage(40.0f); 
                            ast.isActive = false;     
                            spawnExplosion(ast.x, ast.y, sf::Color::White, 15);
                            
                            if (player.getHealth() <= 0.0f) {
                                spawnExplosion(player.x, player.y, sf::Color::Cyan, 40);
                                player.isActive = false; 
                                respawnTimer = 2.0f;     
                            }
                        }
                    }
                }

                // D. Bullet vs. Enemy
                for (auto& enemy : enemies) {
                    if (!enemy.isActive) continue;
                    for (auto& bullet : bullets) {
                        if (bullet.lifespan <= 0.0f || bullet.isEnemy) continue; 
                        float dx = enemy.x - bullet.x;
                        float dy = enemy.y - bullet.y;
                        if (std::sqrt(dx*dx + dy*dy) < 25.0f) {
                            bullet.lifespan = 0.0f; 
                            
                            // Check if the enemy died from this bullet
                            if (enemy.takeDamage(25.0f)) {
                                spawnExplosion(enemy.x, enemy.y, sf::Color::Red, 25); 
                                score += 50; 
                                
                                // 20% Health, 10% Core Drop
                                int dropChance = std::rand() % 100;
                                if (dropChance < 20) {
                                    healthDrops.push_back(HealthDrop(enemy.x, enemy.y));
                                } else if (dropChance < 30) {
                                    coreDrops.push_back(SpareCoreDrop(enemy.x, enemy.y));
                                }
                                
                            } else {
                                // If they didn't die, just spawn a small spark
                                spawnExplosion(enemy.x, enemy.y, sf::Color::White, 5); 
                            }
                        }
                    }
                }

                // E. Bullet vs. Player
                if (player.isActive) {
                    for (auto& bullet : bullets) {
                        if (bullet.lifespan <= 0.0f || !bullet.isEnemy) continue; 
                        float dx = player.x - bullet.x;
                        float dy = player.y - bullet.y;
                        float dist = std::sqrt(dx*dx + dy*dy);
                        
                        // --- NEW: SHIELD COLLISION (Radius 35) ---
                        if (player.getIsShieldActive() && dist < 35.0f) {
                            bullet.lifespan = 0.0f;          // Destroy the bullet
                            player.addHeat(15.0f);           // Massive heat spike per bullet!
                            spawnExplosion(bullet.x, bullet.y, sf::Color::Green, 8); // Shield spark
                            continue; // Skip the hull check below
                        }

                        // --- ORIGINAL: HULL COLLISION (Radius 20) ---
                        if (dist < 20.0f) {
                            bullet.lifespan = 0.0f;
                            player.takeDamage(20.0f); 
                            spawnExplosion(player.x, player.y, sf::Color::Yellow, 10); 
                            
                            if (player.getHealth() <= 0.0f) {
                                spawnExplosion(player.x, player.y, sf::Color::Cyan, 40);
                                player.isActive = false;
                                respawnTimer = 2.0f;
                            }
                        }
                    }
                }


                for (auto& drop : healthDrops) {
                    drop.update(deltaTime);
                    if (drop.isActive && player.isActive) {
                        float dx = player.x - drop.x;
                        float dy = player.y - drop.y;
                        if (std::sqrt(dx*dx + dy*dy) < 50.0f) { // Pickup Radius
                            drop.isActive = false; 
                            player.heal(30.0f); // Heal 30 HP
                            spawnExplosion(drop.x, drop.y, sf::Color::Green, 15); // Green healing spark!
                        }
                    }
                }
                // Update and Collect Core Drops
                for (auto& drop : coreDrops) {
                    drop.update(deltaTime);
                    if (drop.isActive && player.isActive) {
                        float dx = player.x - drop.x; float dy = player.y - drop.y;
                        if (std::sqrt(dx*dx + dy*dy) < 35.0f) { 
                            drop.isActive = false; 
                            player.addSpareCore();
                            spawnExplosion(drop.x, drop.y, sf::Color::Green, 15); 
                        }
                    }
                }

                // Update and Detonate Bombs
                for (auto& bomb : bombs) {
                    bomb.update(deltaTime);
                    
                    // CHANGED: We use !damageDealt so this destruction logic only triggers EXACTLY ONCE
                    if (bomb.hasDetonated && !bomb.damageDealt) {
                        bomb.damageDealt = true; // Lock out future damage checks

                        spawnExplosion(bomb.x, bomb.y, sf::Color::Cyan, 150);

                        // 1. Vaporize Asteroids
                        for (auto& ast : asteroids) {
                            if (ast.isActive && std::sqrt(std::pow(ast.x - bomb.x, 2) + std::pow(ast.y - bomb.y, 2)) < bomb.maxRadius) {
                                ast.isActive = false;
                                spawnExplosion(ast.x, ast.y, sf::Color::White, 15);
                                score += 10;
                            }
                        }
                        // 2. Vaporize Enemies
                        for (auto& enemy : enemies) {
                            if (enemy.isActive && std::sqrt(std::pow(enemy.x - bomb.x, 2) + std::pow(enemy.y - bomb.y, 2)) < bomb.maxRadius) {
                                enemy.isActive = false;
                                spawnExplosion(enemy.x, enemy.y, sf::Color::Red, 25);
                                score += 50;
                            }
                        }
                        // 3. Vaporize Player
                        if (player.isActive && std::sqrt(std::pow(player.x - bomb.x, 2) + std::pow(player.y - bomb.y, 2)) < bomb.maxRadius) {
                            player.takeDamage(100.0f); // Instant Death
                            if (player.getHealth() <= 0.0f) {
                                spawnExplosion(player.x, player.y, sf::Color::Red, 40);
                                player.isActive = false;
                                respawnTimer = 2.0f;
                            }
                        }
                        // DELETED: bomb.isActive = false; 
                        // The bomb will now delete itself when the visual shockwave is finished!
                    }
                }
                // 6. Check Win/Loss State Transitions
                if (!player.isActive) {
                    respawnTimer -= deltaTime;
                    if (respawnTimer <= 0.0f) {
                        currentState = GameState::GAMEOVER; // Dead!
                    }
                } else if (enemies.empty()) {
                    currentState = GameState::GAMEOVER; // Victory!
                }
            } // END PLAYING STATE UPDATES
            
            // Allow explosions to finish rendering even on the game over screen
            for (auto& p : particles) p.update(deltaTime);

            // Cleanup Dead Objects
            enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const EnemyShip& e) { return !e.isActive; }), enemies.end());
            healthDrops.erase(std::remove_if(healthDrops.begin(), healthDrops.end(), [](const HealthDrop& h) { return !h.isActive; }), healthDrops.end());
            asteroids.erase(std::remove_if(asteroids.begin(), asteroids.end(), [](const Asteroid& a) { return !a.isActive; }), asteroids.end());
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return b.lifespan <= 0.0f; }), bullets.end());
            coreDrops.erase(std::remove_if(coreDrops.begin(), coreDrops.end(), [](const SpareCoreDrop& c) { return !c.isActive; }), coreDrops.end());
            bombs.erase(std::remove_if(bombs.begin(), bombs.end(), [](const CoreBomb& b) { return !b.isActive; }), bombs.end());
            particles.erase(std::remove_if(particles.begin(), particles.end(), [](const Particle& p) { return p.lifespan <= 0.0f; }), particles.end());
            
            // ==========================================
            // RENDER LOGIC
            // ==========================================
            window.clear(sf::Color::Black);
            
            if (currentState == GameState::MENU) {
                // --- DRAW MENU ---
                window.setView(window.getDefaultView());
                window.draw(titleLabel);
                window.draw(startPromptLabel);
                window.draw(instructionLabel1);
                window.draw(instructionLabel2);
                window.draw(instructionLabel3);
                window.draw(instructionLabel4);
                window.draw(instructionLabel5);

            } else {
                // --- DRAW GAMEPLAY (Used in both PLAYING and GAMEOVER) ---
                window.setView(camera);
                window.draw(stars); 
                window.draw(worldBorder);

                for (auto& enemy : enemies) enemy.draw(window); 
                for (auto& drop : healthDrops) drop.draw(window);
                player.draw(window);
                for (auto& ast : asteroids) ast.draw(window);
                for (auto& bullet : bullets) bullet.draw(window);
                for (auto& drop : coreDrops) drop.draw(window);
                for (auto& bomb : bombs) bomb.draw(window);
                for (auto& p : particles) p.draw(window);
            
                // RADAR DISPLAY
                window.setView(radarView);
                window.draw(radarBackground); 
                player.drawRadar(window); 
                for (auto& enemy : enemies) enemy.drawRadar(window);
                for (auto& drop : healthDrops) drop.drawRadar(window);
                for (auto& drop : coreDrops) drop.drawRadar(window);
                
                // HUD DISPLAY
                window.setView(window.getDefaultView());
                coreLabel.setString("SPARE CORES: " + std::to_string(player.getSpareCores()));
                window.draw(coreLabel);
                if (currentState == GameState::GAMEOVER) {
                    // --- DRAW GAME OVER OVERLAY ---
                    sf::RectangleShape darken(sf::Vector2f(2560.f, 1440.f));
                    darken.setFillColor(sf::Color(0, 0, 0, 150));
                    window.draw(darken);

                    if (enemies.empty()) {
                        window.draw(victoryLabel);
                    } else {
                        window.draw(gameOverLabel);
                    }
                    
                    finalScoreLabel.setString("FINAL SCORE: " + std::to_string(score));
                    window.draw(finalScoreLabel);
                    window.draw(restartPromptLabel);

                } else if (player.isActive) {
                    // --- DRAW ACTIVE HUD ---
                    float temp = player.getReactorTemp();
                    int numSegments = 7;
                    float segWidth = 15.0f;
                    float segHeight = 50.0f;
                    float spacing = 6.0f;
                    float startX = 30.0f; 
                    float startY = 50.0f; 
                    
                    bool isOverheating = (temp >= 100.0f);
                    sf::Color currentFillColor;
                    if (isOverheating || temp >= (100.0f * 6.0f / 7.0f)) currentFillColor = sf::Color::Red;       
                    else if (temp >= (100.0f * 4.0f / 7.0f)) currentFillColor = sf::Color::Yellow;    
                    else currentFillColor = sf::Color(50, 150, 255); 
                    
                    tempLabel.setPosition(sf::Vector2f(startX, 25.0f)); 
                    window.draw(tempLabel);

                    for (int i = 0; i < numSegments; ++i) {
                        sf::RectangleShape outline(sf::Vector2f(segWidth, segHeight));
                        outline.setPosition(sf::Vector2f(startX + i * (segWidth + spacing), startY));
                        outline.setFillColor(sf::Color::Transparent);
                        outline.setOutlineThickness(2.0f);
                        
                        sf::Color outlineColor;
                        if (isOverheating) outlineColor = sf::Color::Red; 
                        else {
                            if (i < 4) outlineColor = sf::Color(50, 150, 255); 
                            else if (i < 6) outlineColor = sf::Color::Yellow;  
                            else outlineColor = sf::Color::Red;                
                        }
                        
                        outline.setOutlineColor(outlineColor);
                        window.draw(outline);
                        
                        float segMin = i * (100.0f / numSegments);
                        float segMax = (i + 1) * (100.0f / numSegments);
                        
                        if (temp > segMin) {
                            float fillRatio = 1.0f;
                            if (temp < segMax) fillRatio = (temp - segMin) / (segMax - segMin);
                            
                            float fillHeight = segHeight * fillRatio;
                            sf::RectangleShape fill(sf::Vector2f(segWidth, fillHeight));
                            fill.setPosition(sf::Vector2f(startX + i * (segWidth + spacing), startY + (segHeight - fillHeight)));
                            fill.setFillColor(currentFillColor);
                            window.draw(fill);
                        }
                    }

                    // HUD Health
                    float hp = player.getHealth();
                    float barWidth = 400.0f;
                    float barHeight = 20.0f;
                    float barX = (2560.0f / 2.0f) - (barWidth / 2.0f); 
                    float barY = 50.0f; 
                    
                    healthLabel.setPosition(sf::Vector2f(barX, 25.0f));
                    window.draw(healthLabel);

                    sf::RectangleShape hpBg(sf::Vector2f(barWidth, barHeight));
                    hpBg.setPosition(sf::Vector2f(barX, barY));
                    hpBg.setFillColor(sf::Color(50, 0, 0, 150));
                    hpBg.setOutlineThickness(2.0f);
                    hpBg.setOutlineColor(sf::Color::White);
                    
                    sf::RectangleShape hpFg(sf::Vector2f(barWidth * (hp / 100.0f), barHeight));
                    hpFg.setPosition(sf::Vector2f(barX, barY));
                    
                    if (hp > 50.0f) hpFg.setFillColor(sf::Color::Green);
                    else if (hp > 25.0f) hpFg.setFillColor(sf::Color::Yellow);
                    else hpFg.setFillColor(sf::Color::Red);
                    
                    window.draw(hpBg);
                    window.draw(hpFg);

                    // HUD Score
                    scoreLabel.setString("SCORE: " + std::to_string(score));
                    window.draw(scoreLabel);
                }
            } // END DRAW GAMEPLAY
            
            // CROSSHAIR ALWAYS ON TOP
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f floatMousePos(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
            crosshairHorizontal.setPosition(floatMousePos);
            crosshairVertical.setPosition(floatMousePos);
            crosshairCenter.setPosition(floatMousePos);
            window.setView(window.getDefaultView()); // Force to screen space
            window.draw(crosshairHorizontal);
            window.draw(crosshairVertical);
            window.draw(crosshairCenter);
            
            window.display();
        }
    }
};

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Game game;
    game.run();
    return 0;
}