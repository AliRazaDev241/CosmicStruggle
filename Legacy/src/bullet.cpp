#include "bullet.hpp"
#include <raylib.h>
#include <cmath>



// same name as the class so its a constructor 
// :: shows that its a member of the class
Bullet::Bullet(Vector2 position, float angleToMouse)
{
    // this points to member of current class member variables
    this->position = position;
    this->angleToMouse = angleToMouse;

    float angleInRadians = angleToMouse * (PI / 180.0f);
    velocity.x = cos(angleInRadians) * bulletSpeed; // x component of velocity
    velocity.y = sin(angleInRadians) * bulletSpeed; 



}

void Bullet::bulletDraw(Texture2D bulletTexture){
    float width = 16.0f;  // Width of the rectangle
    float height = 16.0f; // Height of the rectangle

    // Source rectangle (defines the part of the texture to draw)
    Rectangle sourceRect = { 0.0f, 0.0f, (float)bulletTexture.width, (float)bulletTexture.height };

    // Destination rectangle (defines where to draw and scale the texture)
    Rectangle destRect = { position.x, position.y, width * 3.8f, height * 3.8f }; // Apply scaling directly here

    // Calculate the origin point (center of the rectangle for rotation)
    Vector2 origin = { width / 2.0f, height / 2.0f };

    // Draw with specified rotation and origin
    DrawTexturePro(bulletTexture, sourceRect, destRect, origin, angleToMouse, WHITE);
}

void Bullet::bulletUpdate(Vector2 mouseCords){
    // calculate unit vector and multiply by recoil strength 

    position.x += velocity.x; 
    position.y += velocity.y;

    // Check for screen boundaries
    if (position.x > float(GetScreenWidth()) || position.x < 0 || 
        position.y > float(GetScreenHeight()) || position.y < 0) {
        isAlive = false; // Mark the bullet as not alive if it goes off-screen
    }

}



