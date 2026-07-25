#include "enemy.hpp"
#include <cmath>

Enemy::Enemy(Texture2D enemyTexture, Vector2 position){
    this->enemyTexture = enemyTexture;
    this->position = position;
    

}

void Enemy::Draw(float rotationAngle){
    float width = 128.0f; // Width of the rectangle
    float height = 128.0f; // Height of the rectangle

    // Source rectangle (defines the part of the texture to draw)
    Rectangle sourceRect = { 0.0f, 0.0f, (float)enemyTexture.width, (float)enemyTexture.height };

    // Destination rectangle (defines where to draw and scale the texture)
    Rectangle destRect = { position.x, position.y, width, height };

    // Calculate the origin point (center of the rectangle for rotation)
    Vector2 origin = { width / 2.0f, height / 2.0f };

    // Keep rotation within 0-360 degrees
    if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;

    // Draw with specified rotation and origin
    DrawTexturePro(enemyTexture, sourceRect, destRect, origin, rotationAngle, WHITE);
}

void Enemy::Update(Vector2 playerPosition){
    Vector2 unitVector = { playerPosition.x - position.x, playerPosition.y - position.y };

    // Normalize the direction vector to get a consistent speed
    float magnitude = sqrt(unitVector.x * unitVector.x + unitVector.y * unitVector.y);
    if (magnitude != 0) {
        unitVector.x /= magnitude;
        unitVector.y /= magnitude;
    }

    // Move the enemy a certain speed towards the player
    position.x += unitVector.x * speed;
    position.y += unitVector.y * speed;

}