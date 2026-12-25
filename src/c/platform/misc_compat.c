/* Small misc Win32 helpers */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <time.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char *mugen_strlwr(char *s)
{
    if (s) for (char *p = s; *p; p++) *p = (char)tolower((unsigned char)*p);
    return s;
}

/* ---- timeGetTime family (winmm) ---- */
DWORD timeGetTime(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (DWORD)((unsigned long long)ts.tv_sec * 1000ull +
                   ts.tv_nsec / 1000000ull);
}
void timeBeginPeriod(unsigned int ms) { (void)ms; }
void timeEndPeriod(unsigned int ms)   { (void)ms; }