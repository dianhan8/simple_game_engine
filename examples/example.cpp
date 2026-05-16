#include <SDL3/SDL.h>
#include <iostream>

struct Vec2
{
    float x = 0;
    float y = 0;
};

struct AABB
{
    Vec2 min;
    Vec2 max;
};

struct Player
{
    Vec2 position;
    float rotation = 0;
    Vec2 scale;
    Vec2 collision;
    AABB aabb;
};

struct Enemy
{
    Vec2 position;
    float rotation = 0;
    Vec2 scale;
    Vec2 collision;
    AABB aabb;
};

enum AnimationType
{
    Idle,
    Running,
    Jump
};

bool IsCollided(AABB& a, AABB& b) {
    return
        a.max.x >= b.min.x &&
        a.max.y >= b.min.y &&
        a.min.x <= b.max.x &&
        a.min.y <= b.min.y;       
}

int main()
{
    /**
     * Membuat sebuah program dimana enemy akan mengejar player,
     * jika enemy menyentuh player maka player dead
     */
    Player player;
    player.position.x = 500;
    player.position.y = 500;
    player.collision.x = 80;
    player.collision.y = 80;
    player.aabb = {
        .min{
            .x = player.position.x - player.collision.x,
            .y = player.position.y - player.collision.y},
        .max{
            .x = player.position.x + player.collision.x,
            .y = player.position.y + player.collision.y,
        }};

    Enemy enemy;
    enemy.position.x = 0;
    enemy.position.y = 0;
    enemy.collision.x = 80;
    enemy.collision.y = 80;
    enemy.aabb = {
        .min{
            .x = enemy.position.x - enemy.collision.x,
            .y = enemy.position.y - enemy.collision.y},
        .max{
            .x = enemy.position.x + enemy.collision.x,
            .y = enemy.position.y + enemy.collision.y,
        }};

    bool isRunning = false;
    Uint64 lastTime = SDL_GetPerformanceCounter();

    float speed = 10.f;

    for (int i = 0; i < 5; i++)
    {
        std::cout << i << "\n";
    }

    while (isRunning)
    {
        Uint64 currentTime = SDL_GetPerformanceCounter();

        float dt = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
        lastTime = currentTime;

        Vec2 direction = {
            .x = player.position.x - enemy.position.x,
            .y = player.position.y - enemy.position.y};

        enemy.position.x += direction.x * speed * dt;
        enemy.position.y += direction.y * speed * dt;

        enemy.aabb = {
            .min{
                .x = enemy.position.x - enemy.collision.x,
                .y = enemy.position.y - enemy.collision.y},
            .max{
                .x = enemy.position.x + enemy.collision.x,
                .y = enemy.position.y + enemy.collision.y,
            }};

        bool is_enemy_collided = IsCollided(player.aabb, enemy.aabb);
        std::printf("Player still alive \n");
        std::printf("Enemy Direction x: %f, y: %f \n", direction.x, direction.y);

        if (is_enemy_collided) {
            isRunning = false;
        }
    }

    std::printf("Player is dead \n");
}