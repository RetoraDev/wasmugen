#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define SCREEN_W 320
#define SCREEN_H 240
#define BOX_SIZE 32

static SDL_Window *g_window;
static SDL_Renderer *g_renderer;
static int g_x = 0;
static int g_y = 0;
static int g_vx = 3;
static int g_vy = 2;
static int g_frames = 0;

static void mainloop(void)
{
    SDL_Event event;
    SDL_Rect box;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
#ifdef __EMSCRIPTEN__
            emscripten_cancel_main_loop();
#endif
            SDL_DestroyRenderer(g_renderer);
            SDL_DestroyWindow(g_window);
            SDL_Quit();
            exit(0);
        }
    }

    g_x += g_vx;
    g_y += g_vy;
    if (g_x < 0) {
        g_x = 0;
        g_vx = -g_vx;
    } else if (g_x > SCREEN_W - BOX_SIZE) {
        g_x = SCREEN_W - BOX_SIZE;
        g_vx = -g_vx;
    }
    if (g_y < 0) {
        g_y = 0;
        g_vy = -g_vy;
    } else if (g_y > SCREEN_H - BOX_SIZE) {
        g_y = SCREEN_H - BOX_SIZE;
        g_vy = -g_vy;
    }

    SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255);
    SDL_RenderClear(g_renderer);

    box.x = g_x;
    box.y = g_y;
    box.w = BOX_SIZE;
    box.h = BOX_SIZE;
    SDL_SetRenderDrawColor(g_renderer, 255, 64, 64, 255);
    SDL_RenderFillRect(g_renderer, &box);

    SDL_RenderPresent(g_renderer);

    g_frames++;
    if (g_frames % 60 == 0) {
        printf("[test_renderer] frame=%d box=(%d,%d) vel=(%d,%d)\n",
               g_frames, g_x, g_y, g_vx, g_vy);
        fflush(stdout);
    }
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "[test_renderer] SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    g_window = SDL_CreateWindow("SDL Renderer test (WebGL)",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                SCREEN_W, SCREEN_H, 0);
    if (g_window == NULL) {
        fprintf(stderr, "[test_renderer] SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_ACCELERATED);
    if (g_renderer == NULL) {
        fprintf(stderr, "[test_renderer] SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_window);
        SDL_Quit();
        return 1;
    }

    SDL_RendererInfo info;
    if (SDL_GetRendererInfo(g_renderer, &info) == 0) {
        printf("[test_renderer] init ok %dx%d renderer=%s\n",
               SCREEN_W, SCREEN_H, info.name != NULL ? info.name : "?");
    } else {
        printf("[test_renderer] init ok %dx%d\n", SCREEN_W, SCREEN_H);
    }
    fflush(stdout);

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(mainloop, 60, 1);
#else
    for (;;) {
        mainloop();
        SDL_Delay(16);
    }
#endif

    return 0;
}
