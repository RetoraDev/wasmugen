#include <SDL.h>
#include <SDL_mixer.h>

int Mix_QuerySpec(int *frequency, Uint16 *format, int *channels)
{
    if (frequency) *frequency = 44100;
    if (format)    *format    = AUDIO_S16SYS;
    if (channels)  *channels  = 2;
    return 1;
}

int Mix_QuerySpecEx(int *frequency, Uint16 *format, int *channels, int *chunksize)
{
    if (frequency) *frequency = 44100;
    if (format)    *format    = AUDIO_S16SYS;
    if (channels)  *channels  = 2;
    if (chunksize) *chunksize = 1024;
    return 1;
}