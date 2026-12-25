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
static SDL_Surface *g_surface;
static int g_x = 0;
static int g_y = 0;
static int g_vx = 3;
static int g_vy = 2;
static int g_frames = 0;

static void mainloop(void)
{
    SDL_Event event;
    SDL_Rect box;
    Uint32 background;
    Uint32 color;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
#ifdef __EMSCRIPTEN__
            emscripten_cancel_main_loop();
#endif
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

    background = SDL_MapRGB(g_surface->format, 0, 0, 0);
    color = SDL_MapRGB(g_surface->format, 255, 64, 64);
    SDL_FillRect(g_surface, NULL, background);

    box.x = g_x;
    box.y = g_y;
    box.w = BOX_SIZE;
    box.h = BOX_SIZE;
    SDL_FillRect(g_surface, &box, color);

    SDL_UpdateWindowSurface(g_window);

    g_frames++;
    if (g_frames % 60 == 0) {
        printf("[test_surface] frame=%d box=(%d,%d) vel=(%d,%d)\n",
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
        fprintf(stderr, "[test_surface] SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    g_window = SDL_CreateWindow("SDL Surface test (Canvas)",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                SCREEN_W, SCREEN_H, 0);
    if (g_window == NULL) {
        fprintf(stderr, "[test_surface] SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    g_surface = SDL_GetWindowSurface(g_window);
    if (g_surface == NULL) {
        fprintf(stderr, "[test_surface] SDL_GetWindowSurface failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_window);
        SDL_Quit();
        return 1;
    }

    printf("[test_surface] init ok %dx%d bpp=%d\n",
           SCREEN_W, SCREEN_H, g_surface->format->BitsPerPixel);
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
