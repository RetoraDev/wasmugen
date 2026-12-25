#include "sdl2_keys.h"
#include <string.h>

typedef struct Sdl2KeyMapEntry {
    SDL_Scancode scancode;
    int legacy;
} Sdl2KeyMapEntry;

static const Sdl2KeyMapEntry sdl2_key_map[] = {
    { SDL_SCANCODE_KP_0, SDLK_KP0 },
    { SDL_SCANCODE_KP_1, SDLK_KP1 },
    { SDL_SCANCODE_KP_2, SDLK_KP2 },
    { SDL_SCANCODE_KP_3, SDLK_KP3 },
    { SDL_SCANCODE_KP_4, SDLK_KP4 },
    { SDL_SCANCODE_KP_5, SDLK_KP5 },
    { SDL_SCANCODE_KP_6, SDLK_KP6 },
    { SDL_SCANCODE_KP_7, SDLK_KP7 },
    { SDL_SCANCODE_KP_8, SDLK_KP8 },
    { SDL_SCANCODE_KP_9, SDLK_KP9 },
    { SDL_SCANCODE_KP_PERIOD, SDLK_KP_PERIOD },
    { SDL_SCANCODE_KP_DIVIDE, SDLK_KP_DIVIDE },
    { SDL_SCANCODE_KP_MULTIPLY, SDLK_KP_MULTIPLY },
    { SDL_SCANCODE_KP_MINUS, SDLK_KP_MINUS },
    { SDL_SCANCODE_KP_PLUS, SDLK_KP_PLUS },
    { SDL_SCANCODE_KP_ENTER, SDLK_KP_ENTER },
    { SDL_SCANCODE_KP_EQUALS, SDLK_KP_EQUALS },
    { SDL_SCANCODE_UP, SDLK_UP },
    { SDL_SCANCODE_DOWN, SDLK_DOWN },
    { SDL_SCANCODE_RIGHT, SDLK_RIGHT },
    { SDL_SCANCODE_LEFT, SDLK_LEFT },
    { SDL_SCANCODE_INSERT, SDLK_INSERT },
    { SDL_SCANCODE_HOME, SDLK_HOME },
    { SDL_SCANCODE_END, SDLK_END },
    { SDL_SCANCODE_PAGEUP, SDLK_PAGEUP },
    { SDL_SCANCODE_PAGEDOWN, SDLK_PAGEDOWN },
    { SDL_SCANCODE_F1, SDLK_F1 },
    { SDL_SCANCODE_F2, SDLK_F2 },
    { SDL_SCANCODE_F3, SDLK_F3 },
    { SDL_SCANCODE_F4, SDLK_F4 },
    { SDL_SCANCODE_F5, SDLK_F5 },
    { SDL_SCANCODE_F6, SDLK_F6 },
    { SDL_SCANCODE_F7, SDLK_F7 },
    { SDL_SCANCODE_F8, SDLK_F8 },
    { SDL_SCANCODE_F9, SDLK_F9 },
    { SDL_SCANCODE_F10, SDLK_F10 },
    { SDL_SCANCODE_F11, SDLK_F11 },
    { SDL_SCANCODE_F12, SDLK_F12 },
    { SDL_SCANCODE_F13, SDLK_F13 },
    { SDL_SCANCODE_F14, SDLK_F14 },
    { SDL_SCANCODE_F15, SDLK_F15 },
    { SDL_SCANCODE_NUMLOCKCLEAR, SDLK_NUMLOCK },
    { SDL_SCANCODE_CAPSLOCK, SDLK_CAPSLOCK },
    { SDL_SCANCODE_SCROLLLOCK, SDLK_SCROLLOCK },
    { SDL_SCANCODE_RSHIFT, SDLK_RSHIFT },
    { SDL_SCANCODE_LSHIFT, SDLK_LSHIFT },
    { SDL_SCANCODE_RCTRL, SDLK_RCTRL },
    { SDL_SCANCODE_LCTRL, SDLK_LCTRL },
    { SDL_SCANCODE_RALT, SDLK_RALT },
    { SDL_SCANCODE_LALT, SDLK_LALT },
    { SDL_SCANCODE_LGUI, SDLK_LSUPER },
    { SDL_SCANCODE_RGUI, SDLK_RSUPER },
    { SDL_SCANCODE_MODE, SDLK_MODE },
    { SDL_SCANCODE_APPLICATION, SDLK_MENU },
    { SDL_SCANCODE_PAUSE, SDLK_PAUSE },
    { SDL_SCANCODE_PRINTSCREEN, SDLK_PRINT },
    { SDL_SCANCODE_SYSREQ, SDLK_SYSREQ },
    { SDL_SCANCODE_HELP, SDLK_HELP },
    { SDL_SCANCODE_POWER, SDLK_POWER },
    { SDL_SCANCODE_UNDO, SDLK_UNDO },
};

static int Sdl2Key_LookupScancode(SDL_Scancode scancode)
{
    unsigned int i;

    for (i = 0; i < sizeof(sdl2_key_map) / sizeof(sdl2_key_map[0]); i++) {
        if (sdl2_key_map[i].scancode == scancode) {
            return sdl2_key_map[i].legacy;
        }
    }
    return 0;
}

static SDL_Scancode Sdl2Key_LookupLegacy(int legacy)
{
    unsigned int i;

    for (i = 0; i < sizeof(sdl2_key_map) / sizeof(sdl2_key_map[0]); i++) {
        if (sdl2_key_map[i].legacy == legacy) {
            return sdl2_key_map[i].scancode;
        }
    }
    return SDL_SCANCODE_UNKNOWN;
}

int Sdl2Key_ToLegacy(SDL_Scancode scancode, SDL_Keycode sym)
{
    int key;

    if (scancode != SDL_SCANCODE_UNKNOWN) {
        key = Sdl2Key_LookupScancode(scancode);
        if (key != 0) {
            return key;
        }
    }
    if (sym <= 0) {
        return 0;
    }
    if (sym < 256) {
        if (sym >= 'A' && sym <= 'Z') {
            return (int)sym + ('a' - 'A');
        }
        return (int)sym;
    }
    if (scancode == SDL_SCANCODE_UNKNOWN) {
        scancode = SDL_GetScancodeFromKey(sym);
        return Sdl2Key_LookupScancode(scancode);
    }
    return 0;
}

int Sdl2Key_FromScancode(SDL_Scancode scancode)
{
    int key;

    if (scancode == SDL_SCANCODE_UNKNOWN) {
        return 0;
    }
    key = Sdl2Key_LookupScancode(scancode);
    if (key != 0) {
        return key;
    }
    return Sdl2Key_ToLegacy(scancode, SDL_GetKeyFromScancode(scancode));
}

void Sdl2Key_SyncState(unsigned char *states, int count)
{
    const Uint8 *state;
    int num_scancodes = 0;
    int i;

    if (states == NULL || count <= 0) {
        return;
    }
    memset(states, 0, (size_t)count);
    state = SDL_GetKeyboardState(&num_scancodes);
    if (state == NULL) {
        return;
    }
    if (num_scancodes > SDL_NUM_SCANCODES) {
        num_scancodes = SDL_NUM_SCANCODES;
    }
    for (i = 0; i < num_scancodes; i++) {
        int key;

        if (!state[i]) {
            continue;
        }
        key = Sdl2Key_FromScancode((SDL_Scancode)i);
        if (key > 0 && key < count) {
            states[key] = 1;
        }
    }
}

const char *Sdl2Key_Name(int legacy)
{
    SDL_Scancode scancode;
    const char *name;

    if (legacy <= 0 || legacy >= SDLK_LAST) {
        return "";
    }
    scancode = Sdl2Key_LookupLegacy(legacy);
    if (scancode != SDL_SCANCODE_UNKNOWN) {
        name = SDL_GetKeyName(SDL_GetKeyFromScancode(scancode));
    } else {
        name = SDL_GetKeyName((SDL_Keycode)legacy);
    }
    return name != NULL ? name : "";
}
