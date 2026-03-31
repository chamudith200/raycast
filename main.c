#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>


/*
    1-make the render pipeline. Read a rgb buffer and make it a texture and draw it on the screen.
    2-intialize the map and other related stuff
*/

#define RES_HEIGHT 512
#define RES_WIDTH 512

#define MAP_COLS 8
#define MAP_ROWS 8

enum {
    MAP_EMPTY,
    MAP_WALL
};

typedef struct {
    float x, y;
}Vec2;

typedef struct {
    Vec2 pos;
    Vec2 dir;
    float speed;
    float fov;
}Camera;

typedef struct {
    // Rendering
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;
    SDL_Texture *screen_tex;

    float dt;

    int map[MAP_ROWS][MAP_COLS];

    Camera camera;
}Engine;


int main_loop(Engine *engine); 
int inti_engine(Engine *engine);
void init_map(Engine *engine);
void init_camera(Camera *camera);

void clear_screen(Engine *engine, uint32_t color);


int main() {
    Engine engine;

    main_loop(&engine);


    return 0;
}


int main_loop(Engine *engine) {
    if (inti_engine(engine) != 0) {
        fprintf(stderr, "Engine intialization failed.\n");
        return 1;
    }

    int running = 1;

    while (running) {
        
        while(SDL_PollEvent(&engine->event)) {
            if (engine->event.type == SDL_QUIT) {
                running = 0;
                break;
            }
        }

        if (!running) break;

        // Clear the screen
        clear_screen(engine, 0x0000FFFF);

        SDL_RenderClear(engine->renderer);
        SDL_RenderCopy(engine->renderer, engine->screen_tex, NULL, NULL);
        SDL_RenderPresent(engine->renderer);
    }

}

int inti_engine(Engine *engine) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init() failed: %s\n", SDL_GetError());
        return 1;
    }
    
    engine->window = SDL_CreateWindow("RayCast", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, RES_WIDTH, RES_HEIGHT, SDL_WINDOW_SHOWN);
    if (engine->window == NULL) {
        fprintf(stderr, "Failed to create the window: %s\n", SDL_GetError());
        return 1;
    }

    engine->renderer = SDL_CreateRenderer(engine->window, -1, SDL_RENDERER_ACCELERATED);
    if (engine->renderer == NULL) {
        fprintf(stderr, "Failed to create the renderer: %s\n", SDL_GetError());
        return 1;
    }

    engine->screen_tex = SDL_CreateTexture(engine->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, RES_WIDTH, RES_HEIGHT);
    if (engine->screen_tex == NULL) {
        fprintf(stderr, "Failed to create the screen_texture: %s\n", SDL_GetError());
        return 1;
    }

    init_map(engine);
    init_camera(&engine->camera);
    
    return 0;
}


void init_map(Engine *engine) {
    memset(engine->map, MAP_EMPTY, MAP_ROWS * MAP_COLS * sizeof(int));

    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS;j++) {
            if ((i == 0) || (i == 7) || (j == 0) || (j == 7)) engine->map[i][j] = MAP_WALL;
        }
    }

    // for (int i = 0; i < MAP_ROWS; i++) {
    //     for (int j = 0; j < MAP_COLS;j++) {
    //         printf("%d ", engine->map[i][j]);
    //     }
    //     printf("\n");
    // }
}

void init_camera(Camera *camera) { 
    camera->pos.x = 4.0f;
    camera->pos.y = 4.0f;

    camera->dir.x = 1.0f;
    camera->dir.y = 1.0f;

    camera->speed = 0.1f;

    camera->fov = 1.2;
}

// Set the pixel buffer for a one color
void clear_screen(Engine *engine, uint32_t color) {
    void *pixel_ptr;
    int pitch;

     if (SDL_LockTexture(engine->screen_tex, NULL, &pixel_ptr, &pitch) == 0) {
         SDL_memset4(pixel_ptr, color, RES_HEIGHT * RES_WIDTH);
         SDL_UnlockTexture(engine->screen_tex);
    }
}
