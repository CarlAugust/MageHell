#include <stdint.h>
#include <raylib.h>
#include <raymath.h>
#include <raylib_extra.h>
#include <assert.h>
#include <stdint.h>
#include <vector>

#include <iostream>


// Note to self, i might need something more complex later to handle different types then pure bullets
template <typename T>
struct CircularBuffer {
    std::vector<T> buffer;
    int32_t curr = 0;

    CircularBuffer(size_t size) {
        buffer = std::vector<T>(size);
    }

    T& operator[] (size_t i) {
        return buffer.at(i);
    }
    
    void push(T item) {
        CircularBuffer[curr] = item;
        curr++;
        if (curr >= buffer.size()) curr = 0;
    }

    auto end() {
        return buffer.end();
    }

    auto begin() const {
        return buffer.begin();
    }
};

enum class BulletTypes {
    FRIENDLY_RED = 0,

    UNINITIALIZED,
    TYPECOUNT
};

typedef struct BulletMetaData {
    float radius = 1.0f;
    Texture2D texture;
} BulletMetaData;

typedef struct Bullet {
    Vector2 position = {0.0f, 0.0f};
    BulletTypes type = BulletTypes::UNINITIALIZED;
} Bullet;


typedef struct Player {
    float speed = 240.0f;
    Vector2 position = {0.0f, 0.0f};
    Vector2 size = {20.0f, 20.0f};
} Player;

void HandlePlayerInput(Player &player) {
    float dt = GetFrameTime();

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        player.position.x -= player.speed * dt;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        player.position.x += player.speed * dt;
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        player.position.y -= player.speed * dt;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        player.position.y += player.speed * dt;
    }
}


int main(void) {
    const int32_t screenWidth = 1280;
    const int32_t screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "MageHell dogde the bullets pew pew");
    SetTargetFPS(165);

    Player player = {};
    Camera2D camera = {};
    camera.offset = {(screenWidth - player.size.x) / 2, (screenHeight - player.size.y) / 2};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;


    while (!WindowShouldClose()) {

        float dt = GetFrameTime();
        HandlePlayerInput(player);

        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode2D(camera);

            DrawRectangleV(player.position, player.size, RED); 

        EndMode2D();

        EndDrawing();

    }

    CloseWindow();
    return 0;
}