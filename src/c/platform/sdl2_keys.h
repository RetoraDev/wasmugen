#ifndef MUGEN_SDL2_KEYS_H
#define MUGEN_SDL2_KEYS_H

#include <SDL.h>

#define SDLK_KP0 256
#define SDLK_KP1 257
#define SDLK_KP2 258
#define SDLK_KP3 259
#define SDLK_KP4 260
#define SDLK_KP5 261
#define SDLK_KP6 262
#define SDLK_KP7 263
#define SDLK_KP8 264
#define SDLK_KP9 265
#define SDLK_KP_PERIOD 266
#define SDLK_KP_DIVIDE 267
#define SDLK_KP_MULTIPLY 268
#define SDLK_KP_MINUS 269
#define SDLK_KP_PLUS 270
#define SDLK_KP_ENTER 271
#define SDLK_KP_EQUALS 272
#define SDLK_UP 273
#define SDLK_DOWN 274
#define SDLK_RIGHT 275
#define SDLK_LEFT 276
#define SDLK_INSERT 277
#define SDLK_HOME 278
#define SDLK_END 279
#define SDLK_PAGEUP 280
#define SDLK_PAGEDOWN 281
#define SDLK_F1 282
#define SDLK_F2 283
#define SDLK_F3 284
#define SDLK_F4 285
#define SDLK_F5 286
#define SDLK_F6 287
#define SDLK_F7 288
#define SDLK_F8 289
#define SDLK_F9 290
#define SDLK_F10 291
#define SDLK_F11 292
#define SDLK_F12 293
#define SDLK_F13 294
#define SDLK_F14 295
#define SDLK_F15 296
#define SDLK_NUMLOCK 300
#define SDLK_CAPSLOCK 301
#define SDLK_SCROLLOCK 302
#define SDLK_RSHIFT 303
#define SDLK_LSHIFT 304
#define SDLK_RCTRL 305
#define SDLK_LCTRL 306
#define SDLK_RALT 307
#define SDLK_LALT 308
#define SDLK_RMETA 309
#define SDLK_LMETA 310
#define SDLK_LSUPER 311
#define SDLK_RSUPER 312
#define SDLK_MODE 313
#define SDLK_COMPOSE 314
#define SDLK_HELP 315
#define SDLK_PRINT 316
#define SDLK_SYSREQ 317
#define SDLK_BREAK 318
#define SDLK_MENU 319
#define SDLK_POWER 320
#define SDLK_EURO 321
#define SDLK_UNDO 322
#define SDLK_LAST 323
#define SDLK_PAUSE 19

int Sdl2Key_ToLegacy(SDL_Scancode scancode, SDL_Keycode sym);
int Sdl2Key_FromScancode(SDL_Scancode scancode);
void Sdl2Key_SyncState(unsigned char *states, int count);
const char *Sdl2Key_Name(int legacy);

#endif
