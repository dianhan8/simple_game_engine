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

bool IsCollided(AABB &a, AABB &b)
{
    return a.max.x >= b.min.x &&
           a.max.y >= b.min.y &&
           a.min.x <= b.max.x &&
           a.min.y <= b.max.y;
}

int main()
{
    /**
     * Membuat sebuah program dimana enemy akan mengejar player,
     * jika enemy menyentuh player maka player dead
     */
    Player player;
    player.position.x = 600;
    player.position.y = 600;
    player.collision.x = 80;
    player.collision.y = 80;
    player.aabb = {
        .min{
            .x = player.position.x - player.collision.x * 0.5f,
            .y = player.position.y - player.collision.y * 0.5f},
        .max{
            .x = player.position.x + player.collision.x * 0.5f,
            .y = player.position.y + player.collision.y * 0.5f,
        }};

    Enemy enemy;
    enemy.position.x = -400;
    enemy.position.y = -400;
    enemy.collision.x = 80;
    enemy.collision.y = 80;
    enemy.aabb = {
        .min{
            .x = enemy.position.x - enemy.collision.x * 0.5f,
            .y = enemy.position.y - enemy.collision.y * 0.5f},
        .max{
            .x = enemy.position.x + enemy.collision.x * 0.5f,
            .y = enemy.position.y + enemy.collision.y * 0.5f,
        }};

    bool isRunning = true;
    Uint64 lastTime = SDL_GetPerformanceCounter();

    float speed = 0.5f;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Game Engine", 1280, 720, 0);

    if (!window)
    {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
    {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);

    bool is_enemy_collided = false;

    float playerSpeed = 400.f;
    while (isRunning)
    {
        Uint64 currentTime = SDL_GetPerformanceCounter();

        float dt = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
        lastTime = currentTime;

        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || e.type == SDL_EVENT_QUIT)
            {
                isRunning = false;
            }

            if (e.type == SDL_EVENT_KEY_DOWN)
            {
                switch (e.key.key)
                {
                    case SDLK_W:
                        player.position.y -= playerSpeed * dt;
                        break;

                    case SDLK_A:
                        player.position.x -= playerSpeed * dt;
                        break;

                    case SDLK_S:
                        player.position.y += playerSpeed * dt;
                        break;

                    case SDLK_D:
                        player.position.x += playerSpeed * dt;
                        break;
                }
            }
        }

        Vec2 direction = {
            .x = player.position.x - enemy.position.x,
            .y = player.position.y - enemy.position.y};

        if (!is_enemy_collided)
        {
            enemy.position.x += direction.x * speed * dt;
            enemy.position.y += direction.y * speed * dt;
        }

        player.aabb = {
            .min{
                .x = player.position.x - player.collision.x * 0.5f,
                .y = player.position.y - player.collision.y * 0.5f},
            .max{
                .x = player.position.x + player.collision.x * 0.5f,
                .y = player.position.y + player.collision.y * 0.5f,
            }};

        enemy.aabb = {
            .min{
                .x = enemy.position.x - enemy.collision.x * 0.5f,
                .y = enemy.position.y - enemy.collision.y * 0.5f},
            .max{
                .x = enemy.position.x + enemy.collision.x * 0.5f,
                .y = enemy.position.y + enemy.collision.y * 0.5f,
            }};

        SDL_SetRenderDrawColor(renderer, 24, 24, 32, 255);
        SDL_RenderClear(renderer);

        SDL_FRect playerRect{};
        playerRect.w = player.collision.x;
        playerRect.h = player.collision.y;
        playerRect.x = player.position.x;
        playerRect.y = player.position.y;
        SDL_SetRenderDrawColor(renderer, 0, 255.f, 0, 255.f);
        SDL_RenderFillRect(renderer, &playerRect);

        SDL_FRect enemyRect{};
        enemyRect.w = enemy.collision.x;
        enemyRect.h = enemy.collision.y;
        enemyRect.x = enemy.position.x;
        enemyRect.y = enemy.position.y;
        SDL_SetRenderDrawColor(renderer, 255.f, 0, 0, 255.f);
        SDL_RenderFillRect(renderer, &enemyRect);

        SDL_FRect enemyBoundingRect{};
        enemyBoundingRect.x = enemy.position.x;
        enemyBoundingRect.y = enemy.position.y;
        enemyBoundingRect.w = enemy.aabb.max.x - enemy.aabb.min.x;
        enemyBoundingRect.h = enemy.aabb.max.y - enemy.aabb.min.y;
        SDL_SetRenderDrawColor(renderer, 0, 255.f, 0, 255.f);
        SDL_RenderRect(renderer, &enemyBoundingRect);

        is_enemy_collided = IsCollided(player.aabb, enemy.aabb);
        std::printf("Enemy collided: %d", is_enemy_collided);
        std::printf("Player still alive \n");
        std::printf("Enemy Direction x: %f, y: %f \n", direction.x, direction.y);

        SDL_RenderPresent(renderer);
    }
    std::printf("Player is dead \n");

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}