#ifndef MUGEN_WIN32_COMPAT_H
#define MUGEN_WIN32_COMPAT_H

#if !defined(_MSC_VER)

#include <SDL.h>
#include "sdl2_keys.h"
#include <math.h>

/* ---- MSVC types ---- */
typedef signed char        __int8;
typedef short              __int16;
typedef int                __int32;
typedef long long          __int64;
typedef unsigned char      __uint8;
typedef unsigned short     __uint16;
typedef unsigned int       __uint32;
typedef unsigned long long __uint64;
typedef long               __time32_t;
typedef long long          __time64_t;

/* ---- calling conventions (no-ops on wasm) ---- */
#define __cdecl
#define __stdcall
#define __fastcall
#define __thiscall
#define __vectorcall

/* ---- __declspec ---- */
#define __declspec_noreturn    noreturn
#define __declspec_noinline    noinline
#define __declspec_nothrow     nothrow
#define __declspec_align(x)    aligned(x)
#define __declspec_deprecated  deprecated
#define __declspec_weak        weak
#define __declspec_dllimport
#define __declspec_dllexport
#define __declspec(x)          __attribute__((__declspec_##x))

#ifndef __forceinline
#define __forceinline inline __attribute__((always_inline))
#endif

/* ---- CRT name shims ---- */
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <alloca.h>
#include <wchar.h>

#define _stricmp   strcasecmp
#define _strnicmp  strncasecmp
#define _strdup    strdup
#define _chdir     chdir
#define _getcwd    getcwd
#define _access    access
#define _unlink    unlink
#define _snprintf  snprintf
#define _vsnprintf vsnprintf
#define _alloca    alloca

/* _strlwr/_strupr: MUGEN ships mugen_strlwr; alias. */
extern char *mugen_strlwr(char *s);
#define _strlwr    mugen_strlwr
static inline char *_strupr(char *s) {
    for (char *p = s; p && *p; ++p) if (*p >= 'a' && *p <= 'z') *p -= 32;
    return s;
}

/* ---- Windows scalar types ---- */
typedef int                BOOL;
typedef unsigned char      BYTE;
typedef unsigned short     WORD;
typedef unsigned int       DWORD;
typedef unsigned int       UINT;
typedef int                INT;
typedef long               LONG;
typedef unsigned long      ULONG;
typedef unsigned int       ULONG_PTR;
typedef int                LONG_PTR;
typedef char               CHAR;
typedef wchar_t            WCHAR;
typedef void              *HANDLE;
typedef void              *HWND;
typedef void              *HDC;
typedef void              *HINSTANCE;
typedef void              *HMODULE;
typedef void              *LPVOID;
typedef const void        *LPCVOID;
typedef char              *LPSTR;
typedef const char        *LPCSTR;
typedef unsigned short     ATOM;
typedef ULONG_PTR          WPARAM;
typedef LONG_PTR           LPARAM;
typedef LONG_PTR           LRESULT;

#ifndef TRUE
#define TRUE  1
#define FALSE 0
#endif

#define MAX_PATH 260
#define CALLBACK
#define WINAPI
#define APIENTRY

typedef union {
    struct { unsigned int LowPart; int HighPart; };
    long long QuadPart;
} LARGE_INTEGER;

typedef struct {
    LONG left, top, right, bottom;
} RECT, *LPRECT;

typedef struct {
    unsigned short wYear, wMonth, wDayOfWeek, wDay;
    unsigned short wHour, wMinute, wSecond, wMilliseconds;
} SYSTEMTIME;

typedef struct {
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
} FILETIME;

/* ---- atomics ---- */
static inline LONG InterlockedIncrement(LONG volatile *p) { return __sync_add_and_fetch(p, 1); }
static inline LONG InterlockedDecrement(LONG volatile *p) { return __sync_sub_and_fetch(p, 1); }
static inline LONG InterlockedExchange(LONG volatile *p, LONG v) { return __sync_lock_test_and_set(p, v); }
static inline LONG InterlockedCompareExchange(LONG volatile *p, LONG ex, LONG cmp) {
    return __sync_val_compare_and_swap(p, cmp, ex);
}
static inline LONG InterlockedExchangeAdd(LONG volatile *p, LONG v) { return __sync_fetch_and_add(p, v); }

/* ---- critical sections: single-threaded no-ops ---- */
typedef struct { int dummy; } CRITICAL_SECTION;
static inline void InitializeCriticalSection(CRITICAL_SECTION *c) { (void)c; }
static inline void DeleteCriticalSection(CRITICAL_SECTION *c)     { (void)c; }
static inline void EnterCriticalSection(CRITICAL_SECTION *c)      { (void)c; }
static inline void LeaveCriticalSection(CRITICAL_SECTION *c)      { (void)c; }
static inline BOOL TryEnterCriticalSection(CRITICAL_SECTION *c)   { (void)c; return TRUE; }

/* ---- time ---- */
#include <time.h>
static inline DWORD GetTickCount(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (DWORD)((unsigned long long)ts.tv_sec * 1000ull + ts.tv_nsec / 1000000ull);
}
#ifdef __EMSCRIPTEN__
/* Sleep on wasm: use emscripten_sleep(ms) so the browser can run other work.
 * A bare nanosleep/busy-wait freezes the tab. */
#include <emscripten.h>
static inline void Sleep(DWORD ms) { emscripten_sleep(ms); }
#else
static inline void Sleep(DWORD ms) { struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, 0); }
#endif
static inline void OutputDebugStringA(const char *s) { (void)s; }
#define OutputDebugString OutputDebugStringA

/* ---- SEH: strip __try/__except/__finally ---- */
/* Not catchable on wasm. The risky body still runs; handlers become no-ops. */
#define __try     if (1)
#define __except(x) else if (0)
#define __finally
#define __leave   goto __seh_leave
/* Use sites must `__seh_leave: ;` after the block. See note below. */
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define EXCEPTION_CONTINUE_EXECUTION (-1)

/* ---- LoadLibrary / GetProcAddress: unsupported on web ---- */
static inline HMODULE LoadLibraryA(const char *n) { (void)n; return 0; }
#define LoadLibrary LoadLibraryA
static inline void *GetProcAddress(HMODULE h, const char *n) { (void)h; (void)n; return 0; }
static inline BOOL FreeLibrary(HMODULE h) { (void)h; return TRUE; }

/* ---- locale ---- */
#define LOCALE_USER_DEFAULT       0x0400
#define LOCALE_SISO639LANGNAME    0x0059   /* "en" */
#define LOCALE_SISO3166CTRYNAME   0x005A   /* "US" */
#define LOCALE_SLANGUAGE          0x0002
#define LOCALE_IDEFAULTANSICODEPAGE 0x1004

static inline int GetLocaleInfoA(unsigned int locale, unsigned int lctype,
                                 char *buf, int cch)
{
    const char *val = "en";
    (void)locale;
    if (lctype == LOCALE_SISO3166CTRYNAME) val = "US";
    if (!buf || cch <= 0) return (int)strlen(val) + 1;
    strncpy(buf, val, (size_t)cch - 1);
    buf[cch - 1] = '\0';
    return (int)strlen(buf) + 1;
}

/* ---- string helpers ---- */
static inline int lstrlenA(const char *s) { return s ? (int)strlen(s) : 0; }
static inline int lstrcmpiA(const char *a, const char *b) { return strcasecmp(a, b); }
static inline char *lstrcpyA(char *d, const char *s) { strcpy(d, s); return d; }
static inline char *lstrcpynA(char *d, const char *s, int n) {
    if (n > 0) { strncpy(d, s, (size_t)n - 1); d[n - 1] = '\0'; }
    return d;
}
static inline char *lstrcatA(char *d, const char *s) { strcat(d, s); return d; }
#define lstrlen   lstrlenA
#define lstrcmpi  lstrcmpiA
#define lstrcpy   lstrcpyA
#define lstrcpyn  lstrcpynA
#define lstrcat   lstrcatA

/* ---- Win32 dialog/RichEdit types used by error.c ---- */
typedef long long           INT_PTR;
typedef unsigned long long  UINT_PTR;
typedef LONG_PTR            LRESULT;

#define CALLBACK
#define WINAPI
#define APIENTRY

#define WM_INITDIALOG     0x0110
#define WM_COMMAND        0x0111
#define WM_CLOSE          0x0010
#define IDOK              1
#define IDCANCEL          2

#define SM_CXSCREEN       0
#define SM_CYSCREEN       1

#define CP_UTF8           65001

#define ST_DEFAULT        0
#define CFM_FACE          0x20000000
#define CFM_SIZE          0x80000000

typedef struct {
    unsigned int cbSize;
    unsigned int flags;
    unsigned int codepage;
} SETTEXTEX;

typedef struct {
    unsigned int cbSize;
    unsigned int dwMask;
    int          yHeight;
    char         szFaceName[32];
} CHARFORMATA;

static inline int  GetSystemMetrics(int idx) { return idx == SM_CXSCREEN ? 1024 : 768; }
static inline void *CreateSolidBrush(unsigned int color) { (void)color; return 0; }

/* ---- high-resolution timer ---- */
static inline BOOL QueryPerformanceCounter(LARGE_INTEGER *lp)
{
    if (!lp) return FALSE;
    /* Use the monotonic clock. */
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    lp->QuadPart = (long long)ts.tv_sec * 1000000000LL + (long long)ts.tv_nsec;
    return TRUE;
}

static inline BOOL QueryPerformanceFrequency(LARGE_INTEGER *lp)
{
    if (!lp) return FALSE;
    lp->QuadPart = 1000000000LL;  /* 1 GHz — value is arbitrary, ratio matters */
    return TRUE;
}

/* ---- Virtual memory ---- */
#define MEM_COMMIT   0x1000
#define MEM_RESERVE  0x2000
#define MEM_DECOMMIT 0x4000
#define MEM_RELEASE  0x8000
#define MEM_FREE     0x10000

#include <sys/mman.h>

static inline void *VirtualAlloc(void *addr, size_t size, DWORD type, DWORD protect)
{
    (void)addr; (void)protect;
    if (type & MEM_RESERVE) {
        void *p = mmap(NULL, size, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) return NULL;
        return p;
    }
    /* MEM_COMMIT without reserve: assume caller already has memory. */
    return addr;
}

static inline BOOL VirtualFree(void *addr, size_t size, DWORD type)
{
    (void)type;
    if (addr && size) {
        munmap(addr, size);
        return TRUE;
    }
    /* MEM_DECOMMIT with size 0 in the original: no-op, keep the reservation. */
    return TRUE;
}

static inline BOOL VirtualProtect(void *addr, size_t size, DWORD newp, DWORD *oldp)
{
    (void)addr; (void)size; (void)newp;
    if (oldp) *oldp = 0;
    return TRUE;
}

/* ---- more Windows types ---- */
typedef long                HRESULT;
typedef void               *HICON;
typedef void               *HINSTANCE;
typedef unsigned short      ATOM;

/* ---- constants ---- */
#define CSIDL_FONTS          0x0014
#define GCL_HICON            (-14)
#define IDI_APPLICATION      32512
#define WI_ICON              1

/* ---- MAKEINTRESOURCEA ---- */
#define MAKEINTRESOURCEA(i) ((const char *)(unsigned long)(i))

/* ---- stubs ---- */
static inline HMODULE GetModuleHandleA(const char *name) { (void)name; return (void *)1; }
static inline HICON   LoadIconA(HMODULE h, const char *id) { (void)h; (void)id; return 0; }
static inline LONG    SetClassLongA(HWND w, int idx, LONG v) { (void)w; (void)idx; (void)v; return 0; }
static inline HRESULT SHGetFolderPathA(HWND hwnd, int csidl, HANDLE tok, DWORD flags, char *path)
{
    (void)hwnd; (void)csidl; (void)tok; (void)flags;
    if (path) { path[0] = '.'; path[1] = '\0'; }
    return 0; /* S_OK */
}

/* ---- misc ---- */
static inline DWORD GetLastError(void) { return 0; }
static inline void SetLastError(DWORD e) { (void)e; }
static inline BOOL CloseHandle(HANDLE h) { (void)h; return TRUE; }
static inline void ZeroMemory(void *p, size_t n) { memset(p, 0, n); }
static inline void CopyMemory(void *d, const void *s, size_t n) { memcpy(d, s, n); }
static inline void FillMemory(void *p, size_t n, unsigned char v) { memset(p, v, n); }
#define MoveMemory memmove

static inline DWORD GetCurrentThreadId(void) { return 1; }
static inline DWORD GetCurrentProcessId(void) { return 1; }

#define _isnan isnan

#define _finite   isfinite
#define _copysign copysign
#define _hypot    hypot

/* ---- GL stubs (System render mode doesn't use GL) ---- */
#define GL_NO_ERROR            0
#define GL_LIGHTING            0x0B50
#define GL_TEXTURE_1D          0x0DE0
#define GL_TEXTURE_2D          0x0DE1
#define GL_TEXTURE_WRAP_S      0x2802
#define GL_TEXTURE_WRAP_T      0x2803
#define GL_TEXTURE_MIN_FILTER  0x2801
#define GL_TEXTURE_MAG_FILTER  0x2800
#define GL_NEAREST             0x2600
#define GL_LINEAR              0x2601
#define GL_CLAMP               0x2900
#define GL_REPEAT              0x2901
#define GL_TRIANGLE_STRIP      0x0005
#define GL_QUADS               0x0007
#define GL_LINES               0x0001
#define GL_LINE_STRIP          0x0003
#define GL_POINTS              0x0000
#define GL_RGBA                0x1908
#define GL_RGB                 0x1907
#define GL_UNSIGNED_BYTE       0x1401
#define GL_UNSIGNED_INT        0x1405
#define GL_FLOAT               0x1406
#define GL_TRIANGLES           0x0004
#define GL_SCISSOR_TEST        0x0C11
#define GL_COLOR_BUFFER_BIT    0x4000
#define GL_DEPTH_BUFFER_BIT    0x0100
#define GL_STENCIL_BUFFER_BIT  0x0400
#define GL_PROJECTION          0x1701
#define GL_MODELVIEW           0x1700
#define GL_TEXTURE             0x1702
#define GL_BLEND               0x0BE2
#define GL_DEPTH_TEST          0x0B71
#define GL_ALPHA_TEST          0x0BC0
#define GL_SRC_ALPHA           0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_ONE                 1
#define GL_ZERO                0
#define GL_LOGIC_OP            0x0BF1
#define GL_XOR                 0x1506
#define GL_LINE_LOOP           0x0002
#define GL_LINE_SMOOTH         0x0B20
#define GL_POINT_SMOOTH        0x0B10
#define GL_POLYGON_SMOOTH      0x0B41

static inline void glViewport(int x, int y, int w, int h)               { (void)x;(void)y;(void)w;(void)h; }
static inline void glMatrixMode(unsigned int m)                          { (void)m; }
static inline void glClearColor(float r, float g, float b, float a)      { (void)r;(void)g;(void)b;(void)a; }
static inline void glClearDepth(double d)                                { (void)d; }
static inline void glClear(unsigned int m)                               { (void)m; }
static inline void glDisable(unsigned int c)                             { (void)c; }
static inline void glEnable(unsigned int c)                              { (void)c; }
static inline void glBlendFunc(unsigned int s, unsigned int d)           { (void)s;(void)d; }
static inline void glLoadIdentity(void)                                  { }
static inline void glPushMatrix(void)                                    { }
static inline void glPopMatrix(void)                                     { }
static inline void glFlush(void)                                         { }
static inline void gluOrtho2D(double l, double r, double b, double t)    { (void)l;(void)r;(void)b;(void)t; }
static inline void glTexParameteri(unsigned int t, unsigned int p, int v){(void)t;(void)p;(void)v; }
static inline void glBindTexture(unsigned int t, unsigned int x)         { (void)t;(void)x; }
static inline void glBegin(unsigned int m)                               { (void)m; }
static inline void glEnd(void)                                           { }
static inline void glVertex2f(float x, float y)                          { (void)x;(void)y; }
static inline void glVertex3f(float x, float y, float z)                 { (void)x;(void)y;(void)z; }
static inline void glVertex2i(int x, int y)                              { (void)x;(void)y; }
static inline void glTexCoord2f(float u, float v)                        { (void)u;(void)v; }
static inline void glTexCoord2i(int u, int v)                            { (void)u;(void)v; }
static inline void glColor4f(float r, float g, float b, float a)         { (void)r;(void)g;(void)b;(void)a; }
static inline void glColor4ub(unsigned char r, unsigned char g,
                              unsigned char b, unsigned char a)          { (void)r;(void)g;(void)b;(void)a; }
static inline void glColor3f(float r, float g, float b)                  { (void)r;(void)g;(void)b; }
static inline void glColor3ub(unsigned char r, unsigned char g,
                              unsigned char b)                           { (void)r;(void)g;(void)b; }
static inline void glTranslatef(float x, float y, float z)               { (void)x;(void)y;(void)z; }
static inline void glScalef(float x, float y, float z)                   { (void)x;(void)y;(void)z; }
static inline void glRotatef(float a, float x, float y, float z)         { (void)a;(void)x;(void)y;(void)z; }
static inline unsigned int glGetError(void)                              { return 0; }
static inline void glTexImage2D(unsigned int target, int level, int ifmt,
                                int w, int h, int border, unsigned int fmt,
                                unsigned int type, const void *data)
{ (void)target;(void)level;(void)ifmt;(void)w;(void)h;(void)border;(void)fmt;(void)type;(void)data; }
static inline void glGenTextures(int n, unsigned int *t)                 { for (int i=0;i<n;i++) t[i]=0; }
static inline void glDeleteTextures(int n, const unsigned int *t)        { (void)n;(void)t; }
static inline void glTexEnvi(unsigned int target, unsigned int pname, int p)
{ (void)target;(void)pname;(void)p; }
static inline void glPixelStorei(unsigned int pname, int param)          { (void)pname;(void)param; }
static inline void glDepthMask(unsigned char m)                          { (void)m; }
static inline void glAlphaFunc(unsigned int f, float r)                  { (void)f;(void)r; }
static inline void glVertexPointer(int size, unsigned int type, int stride, const void *p)
{ (void)size;(void)type;(void)stride;(void)p; }
static inline void glTexCoordPointer(int size, unsigned int type, int stride, const void *p)
{ (void)size;(void)type;(void)stride;(void)p; }
static inline void glColorPointer(int size, unsigned int type, int stride, const void *p)
{ (void)size;(void)type;(void)stride;(void)p; }
static inline void glEnableClientState(unsigned int cap)                 { (void)cap; }
static inline void glDisableClientState(unsigned int cap)                { (void)cap; }
static inline void glDrawArrays(unsigned int mode, int first, int count) { (void)mode;(void)first;(void)count; }
static inline void glDrawElements(unsigned int mode, int count,
                                  unsigned int type, const void *indices)
{ (void)mode;(void)count;(void)type;(void)indices; }
static inline void glLoadMatrixf(const float *m)                         { (void)m; }
static inline void glMultMatrixf(const float *m)                         { (void)m; }
static inline void glOrtho(double l, double r, double b, double t, double n, double f)
{ (void)l;(void)r;(void)b;(void)t;(void)n;(void)f; }
static inline void glLogicOp(unsigned int op) { (void)op; }

#endif /* !_MSC_VER */
#endif /* MUGEN_WIN32_COMPAT_H */