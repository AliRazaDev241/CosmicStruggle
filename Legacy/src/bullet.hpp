#pragma once
#include <raylib.h>

class Bullet {
    public:
        Bullet(Vector2 position, float angleToMouse);
        void bulletUpdate(Vector2 mouseCords);
        void bulletDraw(Texture2D bulletTexture);
        Vector2 position;
        bool isAlive = true;

    private:
        int bulletSpeed = 10;
        
        Vector2 velocity;
        float angleToMouse;
        

};