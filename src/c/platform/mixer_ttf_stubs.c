/* Fallbacks for SDL 1.2 mixer/ttf functions missing from Emscripten's
 * SDL 1.2 port. Only add if the linker reports them undefined. */

#include <SDL.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

/* ---- SDL_mixer 1.2 gaps ---- */
void Mix_RewindMusic(void) { }
int  Mix_SetMusicPosition(double pos) { (void)pos; return 0; }
void Mix_HookMusic(void (*mix_func)(void *udata, Uint8 *stream, int len), void *arg)
{ (void)mix_func; (void)arg; }

/* ---- SDL_ttf 1.2 gap ---- */
SDL_Surface *TTF_RenderUTF8_Blended(TTF_Font *font, const char *text, SDL_Color fg)
{
    (void)font; (void)text; (void)fg;
    return NULL;    /* no text drawn */
}