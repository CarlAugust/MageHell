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
        buffer[curr] = item;
        curr++;
        if (curr >= buffer.size()) curr = 0;
    }

    auto end() {
        return buffer.end();
    }

    auto begin() {
        return buffer.begin();
    }

    auto begin() const {
        return buffer.cbegin();
    }

    auto end() const {
        return buffer.cend();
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
    Vector2 velocity = {0.0f, 0.0f};
    BulletTypes type = BulletTypes::UNINITIALIZED;
} Bullet;

BulletMetaData bulletMetaDataRegister[static_cast<size_t>(BulletTypes::TYPECOUNT)] = {};
auto bulletBuffer = CircularBuffer<Bullet>(512);

void InitAllBulletTypes() {

    size_t id = static_cast<size_t>(BulletTypes::FRIENDLY_RED);
    bulletMetaDataRegister[id].texture = LoadTextureSafe("assets/bullets/basicred.png");
    bulletMetaDataRegister[id].radius = 4.0f;

}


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

    if (IsKeyDown(KEY_Z)) {
        
        Bullet bullet = { };
        bullet.position = player.position;
        bullet.type = BulletTypes::FRIENDLY_RED;

        bullet.velocity = {480.0f, -480.0f};
        bulletBuffer.push(bullet);

        bullet.velocity = {0.0f, -600.0f};
        bulletBuffer.push(bullet);

        bullet.velocity = {-480.0f, -480.0f};
        bulletBuffer.push(bullet);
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

    InitAllBulletTypes();

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();
        HandlePlayerInput(player);

        for (auto& bullet : bulletBuffer) {
            bullet.position.x += bullet.velocity.x * dt;
            bullet.position.y += bullet.velocity.y * dt;
        }


        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode2D(camera);

            DrawRectangleV(player.position, player.size, RED); 

            for (const auto& bullet : bulletBuffer) {
                if (bullet.type == BulletTypes::UNINITIALIZED) continue;

                DrawTextureV(bulletMetaDataRegister[static_cast<size_t>(bullet.type)].texture, bullet.position, WHITE);
            }


        EndMode2D();

        EndDrawing();

    }

    CloseWindow();
    return 0;
}