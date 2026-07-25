#pragma once
#include <raylib.h>

class Enemy{
    public:
        Enemy(Texture2D enemyTexture, Vector2 position);
        void Update(Vector2 playerPosition);
        void Draw(float enemyRotationAngle);

        bool isAlive = false;
        Texture2D enemyTexture;
        Vector2 position;

    private:
        float speed = 2.0f;

};