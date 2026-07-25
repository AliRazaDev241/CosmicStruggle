    #include <raylib.h>
    #include <cmath>
    #include "bullet.hpp"
    #include "enemy.hpp"
    #include <vector>
    #include <iostream>
    #include <string>
    #include <cstdlib>
    #include <ctime>
    using namespace std;

    // resolution adjust
    // documentation and readable code
    // balancing recoil and gravity


    bool spinningDirectionChecker(int xCords);
    void killBoxDrawer(int screenWidth,int screenHeight, int borderThickness, Color darkRed, Color neonRed);
    bool isDeadChecker(float playerX, float playerY, int playerSize);
    void deathScreenDrawer(char* deathText,char* retryText, float alpha, int screenWidth, int screenHeight, Color black, Color darkRed, int score);
    float angleToMouseCalculator(float playerX,float playerY);
    bool AreCirclesColliding(Vector2 pos1, float radius1, Vector2 pos2, float radius2);
    Vector2 GenerateOffScreenPosition(int screenWidth, int screenHeight);

    enum guns{revolver = 0, shotgun = 1};

    int main(void) 
    {

        
        // game window data
        const int screenWidth = 1280;
        const int screenHeight = 800;
        const int maxFrames = 60; 
        const char gameName[20] = "Cosmic Struggle";
        int score = 0;
        
        // player data
        float playerX = screenWidth/2;
        float playerY = screenHeight/2 - 120;
        float playerVelocityX = 0;
        float playerVelocityY = 0;
        const float recoilStrengthRevolver = 5.0;
        const float recoilStrengthShotgun = 10.0;
        int playerSize = 20;
        const float gravity = 0.05;
        bool isDead = false;
        float rotationAngle = 0;
        float enemyRotationAngle = 0;
        bool spinningLeft = true;
        Vector2 spawnPosition;

        // guns data
        enum guns currentGun = revolver;
        bool revolverShot = false;
        vector<Bullet> bulletList;
        int bulletCounter = 0;
        Vector2 mouseShotcords = {static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY())};

        // Kill border data
        const int borderThickness = 8;
        bool gameOver = false;
        char deathText[20] = "You Died";
        char retryText[20] = "Git Gud";
 



        // Color Data
        Color neonRed = {254, 52, 126, 160};
        Color darkRed = {149, 9, 9, 255};
        Color black = {0, 0, 0, 255};


        // Audio Data
        InitAudioDevice();
        Sound bgMusic = LoadSound("assets/audio/bgMusic.wav");
        SetSoundVolume(bgMusic, 0.45f);
        Sound deathSound = LoadSound("assets/audio/deathSound.wav");
        SetSoundVolume(deathSound, 0.6f);
        Sound shotgunSound = LoadSound("assets/audio/shotgun.wav");
        SetSoundVolume(shotgunSound, 0.25f);
        Sound revolverSound = LoadSound("assets/audio/revolver.wav");
        SetSoundVolume(revolverSound, 0.35f);
        Sound enemyDeathSound = LoadSound("assets/audio/enemyDeath.wav");
        SetSoundVolume(enemyDeathSound, 0.4f);
        Sound playerDeathSound = LoadSound("assets/audio/playerDeath.wav");
        SetSoundVolume(playerDeathSound, 0.8f);
        
        // Sets Title and Size of the game Window
        InitWindow(screenWidth, screenHeight, gameName);
        Image icon = LoadImage("assets/art/icon.png");
        SetWindowIcon(icon);
        UnloadImage(icon);

        float alpha = 0.0f; // Start with fully transparent
        const float fadeSpeed = 3.0f; // Speed of the fade

        // Art Assets Data
        Texture2D backgroundTexture = LoadTexture("assets/art/background.png");
        Texture2D playerTexture = LoadTexture("assets/art/midPlayer.png");

        Texture2D shotgunTexture = LoadTexture("assets/art/shotgun.png");
        Texture2D revolverTexture = LoadTexture("assets/art/revolver.png");
        Texture2D bulletTexture = LoadTexture("assets/art/bullet.png");

        Texture2D blobTexture = LoadTexture("assets/art/blobIdle.png");
        Texture2D frogTexture = LoadTexture("assets/art/frogIdle.png");


        // Sets a limit for the FPS to prevent overworking by PC
        SetTargetFPS(maxFrames);

        Enemy newEnemy(frogTexture, {50, 50});

        // Loops till the window is open
        while(!WindowShouldClose()){
            if(gameOver && IsKeyPressed(KEY_R)){
                gameOver = false;
                isDead = false;
                newEnemy.isAlive = false;
                score = 0;
                playerX = screenWidth/2;
                playerY = screenHeight/2 - 120;
                playerVelocityX = 0;
                playerVelocityY = 0;
                rotationAngle = 0;
                alpha = 0.0f;
                StopSound(deathSound);
            }

            // Event Handling
            if(!newEnemy.isAlive){

                spawnPosition = GenerateOffScreenPosition(screenWidth, screenHeight);
                newEnemy.position = spawnPosition;

                srand(static_cast<unsigned int>(time(0)));  // Seed the random number generator
                int randomInteger = rand() % 2;

                switch(randomInteger){
                    case 0:
                        newEnemy.enemyTexture = frogTexture;
                        break;
                    case 1:
                        newEnemy.enemyTexture = blobTexture;
                        break;
                    default:
                        cout<<"Error in generating a random int between 0-1\n";
                }
                newEnemy.isAlive = true;
            }
            
            // handles recoil
            if(!gameOver){
            if (IsMouseButtonPressed(0)){
                    currentGun = revolver;
                    float angleToMouse = angleToMouseCalculator(playerX, playerY);
                    revolverShot = true;
                    mouseShotcords = {static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY())};

                    Bullet newBullet({playerX + 10, playerY + 10}, angleToMouse); // Create a new Bullet with relevant parameters
                    bulletList.push_back(newBullet); // Add the Bullet object to bulletList
               
                    
                    // draw a market at click
                    int positionVectorX = playerX - GetMouseX(); 
                    int positionVectorY = playerY - GetMouseY();
                    
                    // calculate magnitude of the force
                    float magnitude = sqrt(positionVectorX * positionVectorX + positionVectorY * positionVectorY);  
            

                    // calculate unit vector and multiply by recoil strength 
                    playerVelocityX += (positionVectorX / magnitude) * recoilStrengthRevolver;
                    playerVelocityY += (positionVectorY / magnitude) * recoilStrengthRevolver;

                    // Sends out bullet
                    




                    spinningLeft = spinningDirectionChecker(playerX);
                    // recoil from left click
                    if(spinningLeft){
                        rotationAngle -= 0.85f;
                    }
                    else{
                        rotationAngle += 0.85f;
                    }     
                    PlaySound(revolverSound);

                    bulletList[bulletCounter].isAlive = true; 
                    bulletCounter++;
            }
            
            if (IsMouseButtonPressed(1)){
                    currentGun = shotgun;

                    // draw a market at click
                    int positionVectorX = playerX - GetMouseX(); 
                    int positionVectorY = playerY - GetMouseY();
                    
                    // calculate magnitude of the force
                    float magnitude = sqrt(positionVectorX * positionVectorX + positionVectorY * positionVectorY);  
            
                    // calculate unit vector and multiply by recoil strength 
                    playerVelocityX += (positionVectorX / magnitude) * recoilStrengthShotgun;
                    playerVelocityY += (positionVectorY / magnitude) * recoilStrengthShotgun;


                    spinningLeft = spinningDirectionChecker(playerX);
                    // recoil from right click
                    if(spinningLeft){
                        rotationAngle -= 1.5f;
                    }
                    else{
                        rotationAngle += 1.5f;
                    }

                    PlaySound(shotgunSound);
            }
            }

            // idle spin speed
            if(spinningLeft){
                rotationAngle -= 0.35f;
            }
            else{
                rotationAngle += 0.35f;
            }
            if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
        
            Vector2 playerPosition = { playerX, playerY };

            if(newEnemy.isAlive){
            newEnemy.Update(playerPosition);
            }

            // Begins drawing to the window
            BeginDrawing();

                ClearBackground(WHITE);
                DrawTexture(backgroundTexture, 0, 0, WHITE);        
                DrawFPS(15, 15);

                string scoreText = "Score: " + to_string(score);
                DrawText(scoreText.c_str(), screenWidth - 200, 50, 35, WHITE);

                
                if (gameOver) {
                    alpha += fadeSpeed; // Increase alpha
                    if (alpha > 255){
                        alpha = 255;
                    } // Clamp to max 255
                    deathScreenDrawer(deathText, retryText, alpha, screenWidth, screenHeight, black, darkRed, score);
                    
            }

            for (int i = bulletList.size() - 1; i >= 0; i--) {
                Bullet& bullet = bulletList[i];

                if (bullet.isAlive && !gameOver && revolverShot) {
                    bullet.bulletDraw(bulletTexture);
                    bullet.bulletUpdate(mouseShotcords);
                    if(AreCirclesColliding(bullet.position, 8, newEnemy.position, 64)){
                        bulletList.erase(bulletList.begin() + i);
                        bulletCounter -=1;
                        score += 1;
                        newEnemy.isAlive = false;
                        PlaySound(enemyDeathSound);

                    }
                }

                else if (!bullet.isAlive) {
                    bulletList.erase(bulletList.begin() + i);
                    bulletCounter -=1;
                }

                
            }
                // Draws the player
                if(gameOver == false){
                    
                    if(newEnemy.isAlive){
                    newEnemy.Draw(enemyRotationAngle);
                    }

                    Vector2 playerPosition = { playerX, playerY };
                    Vector2 origin = { playerTexture.width / 2.0f, playerTexture.height / 2.0f }; // Center of the player texture
                    DrawTexturePro(playerTexture, 
                        Rectangle{0, 0, float(playerTexture.width), float(playerTexture.height)}, // Source rectangle (entire texture)
                        Rectangle{playerPosition.x, playerPosition.y, float(playerTexture.width), float(playerTexture.height)}, // Destination rectangle
                        origin, // Set the origin to the center
                        rotationAngle, 
                        WHITE);

                    playerVelocityY += gravity;
                    playerX += playerVelocityX;
                    playerY += playerVelocityY;

                    if(!IsSoundPlaying(bgMusic)){
                        PlaySound(bgMusic);
                    }

                }
                // if player dies
                else if (isDead == false){
                    isDead = true;
                    StopSound(bgMusic);
                    PlaySound(deathSound);
                }

                if(!gameOver){ 
                    // Define origin points for revolver and shotgun
                    Vector2 weaponOriginRevolver = { revolverTexture.width / 2.0f - 26, revolverTexture.height / 2.0f - 13};
                    Vector2 weaponOriginShotgun = { shotgunTexture.width / 2.0f - 24, shotgunTexture.height / 2.0f - 5};

                    enemyRotationAngle += 0.5f;

                    float angleToMouse = angleToMouseCalculator(playerX, playerY);
                    // Calculate the angle to the mouse
                    
                    // Position the gun at the player’s location with centered rotation
                    if(currentGun == revolver) {
                        DrawTexturePro(
                            revolverTexture,
                            Rectangle{0, 0, float(revolverTexture.width), float(revolverTexture.height)}, // Source rectangle
                            Rectangle{playerX , playerY, float(revolverTexture.width) * 0.8f, float(revolverTexture.height) * 0.9f}, // Scaled down to 90%
                            weaponOriginRevolver, // Origin stays at the weapon’s center
                            angleToMouse,
                            WHITE
                        );
                    } else if(currentGun == shotgun) {
                        DrawTexturePro(
                            shotgunTexture,
                            Rectangle{0, 0, float(shotgunTexture.width), float(shotgunTexture.height)}, // Source rectangle
                            Rectangle{playerX, playerY, float(shotgunTexture.width) * 1.5f, float(shotgunTexture.height) * 1.5f}, // Scaled up by 1.5x
                            weaponOriginShotgun, // Origin stays at the weapon’s center
                            angleToMouse,
                            WHITE
                        );
                    }



                    // Draws a hollow Rectangle as the bounding kill box
                    killBoxDrawer(screenWidth,screenHeight, borderThickness, darkRed, neonRed);
                    // Checks for player's collision with the bounding box

                    if(isDeadChecker(playerX, playerY, playerSize) || AreCirclesColliding(playerPosition, 15, newEnemy.position, 64/2)){
                        if(AreCirclesColliding(playerPosition, 15, newEnemy.position, 64/2)){
                            PlaySound(playerDeathSound);
                        }

                        gameOver = true;
                    }
                    else{
                        gameOver = false;
                    }

                }


            EndDrawing();



        }

        

        // Unload all textures
        UnloadTexture(backgroundTexture);
        UnloadTexture(playerTexture);
        UnloadTexture(shotgunTexture);
        UnloadTexture(revolverTexture);
        UnloadTexture(bulletTexture);
        UnloadTexture(blobTexture);
        UnloadTexture(frogTexture);

        // Close audio device and unload all sounds
        UnloadSound(bgMusic);
        UnloadSound(revolverSound);
        UnloadSound(shotgunSound);
        UnloadSound(deathSound);
        UnloadSound(enemyDeathSound);
        UnloadSound(playerDeathSound);
        CloseAudioDevice();

        // closes the window when the loop ends
        CloseWindow();
    } 





    bool spinningDirectionChecker(int xCords){
        if(GetMouseX() > int(xCords)){
            return true;
        }
        else{
            return false;
        }
    }


    void  killBoxDrawer(int screenWidth,int screenHeight, int borderThickness, Color darkRed, Color neonRed){
        Rectangle border = { 0, 0, float(screenWidth), float(screenHeight) };
        DrawRectangleLinesEx(border, borderThickness, darkRed);
        DrawRectangleLinesEx(border, borderThickness, neonRed);



    }


    bool isDeadChecker(float playerX, float playerY, int playerSize){
        if (playerX + playerSize > float(GetScreenWidth()) || playerX + playerSize < 0){ 
                return true;
            }
            // Checks for collision with top and bottom wall
            else if (playerY + playerSize > float(GetScreenHeight()) || playerY + playerSize < 0){
                return true;
            }
            else{
                return false;
            }
    }


    void deathScreenDrawer(char* deathText,char* retryText, float alpha, int screenWidth, int screenHeight, Color black, Color darkRed, int score){
        Color fadedBlack = Fade(black, alpha / 255.0f);
        Color fadedRed = Fade(darkRed, alpha / 255.0f);
        DrawRectangle(0, 0, screenWidth, screenHeight, fadedBlack); // Draw translucent black overlay
        DrawText(deathText, screenWidth/ 2 - 200 , screenHeight/2 - 80 , 100 , fadedRed);
        DrawText(retryText, screenWidth/ 2 - 60 , screenHeight/2 + 80 , 35 , fadedRed);
        DrawText("Press R to Retry", screenWidth/2 - 105 , screenHeight/2 + 180 , 25 , fadedRed);
        string scoreText = "Score: " + to_string(score);
        DrawText(scoreText.c_str(), screenWidth - 200, 50, 35, fadedRed);
    }

    float angleToMouseCalculator(float playerX,float playerY){
        // Get the mouse position
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        return atan2(mouseY - playerY, mouseX - playerX) * (180.0f / PI); // Convert from radians to degrees

    }

    bool AreCirclesColliding(Vector2 pos1, float radius1, Vector2 pos2, float radius2) {
        float dx = pos1.x - pos2.x;
        float dy = pos1.y - pos2.y;
        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = radius1 + radius2;

        return distanceSquared <= radiusSum * radiusSum;
}


Vector2 GenerateOffScreenPosition(int screenWidth, int screenHeight) {
    // Randomly select a side: 0 = left, 1 = right, 2 = top
    int side = rand() % 3;
    Vector2 position;

    switch (side) {
        case 0: // Left side
            position.x = -50; // Off-screen to the left
            position.y = static_cast<float>(rand() % screenHeight); // Random y position within screen height
            break;
        case 1: // Right side
            position.x = static_cast<float>(screenWidth + 50); // Off-screen to the right
            position.y = static_cast<float>(rand() % screenHeight); // Random y position within screen height
            break;
        case 2: // Top side
            position.x = static_cast<float>(rand() % screenWidth); // Random x position within screen width
            position.y = -50; // Off-screen at the top
            break;
    }

    return position;
}
