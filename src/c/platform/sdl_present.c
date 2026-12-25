#include <SDL.h>
#include <emscripten.h>
#include <stdint.h>

typedef struct {
    int w;
    int h;
    int bpp;
    int pitch;
    uintptr_t ptr;
} PresentInfo;

static void present_surface(SDL_Surface *s)
{
    if (!s || !s->pixels || !s->format) return;

    PresentInfo info;
    info.w     = s->w;
    info.h     = s->h;
    info.bpp   = s->format->BytesPerPixel;
    info.pitch = s->pitch;
    info.ptr   = (uintptr_t)s->pixels;

    EM_ASM({
        var info = $0;
        var w = HEAP32[info >> 2];
        var h = HEAP32[(info >> 2) + 1];
        var bpp = HEAP32[(info >> 2) + 2];
        var pitch = HEAP32[(info >> 2) + 3];
        var ptr = HEAP32[(info >> 2) + 4];   /* wasm32: pointers are 4 bytes */

        var canvas = Module['canvas'] || document.getElementById('canvas');
        if (!canvas) return;
        var ctx = canvas.getContext('2d');
        if (!ctx) return;

        if (canvas.width !== w) canvas.width = w;
        if (canvas.height !== h) canvas.height = h;

        var img = ctx.createImageData(w, h);
        var dst = img.data;
        var src = HEAPU8;

        if (bpp === 4) {
            for (var y = 0; y < h; y++) {
                var rowSrc = ptr + y * pitch;
                var rowDst = y * w * 4;
                for (var x = 0; x < w; x++) {
                    var si = rowSrc + x * 4;
                    var di = rowDst + x * 4;
                    dst[di + 0] = src[si + 2];   /* R */
                    dst[di + 1] = src[si + 1];   /* G */
                    dst[di + 2] = src[si + 0];   /* B */
                    dst[di + 3] = 0xFF;
                }
            }
        } else if (bpp === 2) {
            for (var y = 0; y < h; y++) {
                var rowSrc = ptr + y * pitch;
                var rowDst = y * w * 4;
                for (var x = 0; x < w; x++) {
                    var si = rowSrc + x * 2;
                    var v = src[si] | (src[si + 1] << 8);
                    var r = ((v >> 11) & 0x1F) * 255 / 31;
                    var g = ((v >> 5) & 0x3F) * 255 / 63;
                    var b = (v & 0x1F) * 255 / 31;
                    var di = rowDst + x * 4;
                    dst[di + 0] = r;
                    dst[di + 1] = g;
                    dst[di + 2] = b;
                    dst[di + 3] = 0xFF;
                }
            }
        } else {
            return;
        }

        ctx.putImageData(img, 0, 0);
    }, &info);
}

int SDL_Flip(SDL_Surface *screen)
{
    present_surface(screen);
    return 0;
}

void SDL_UpdateRect(SDL_Surface *screen, Sint32 x, Sint32 y, Uint32 w, Uint32 h)
{
    (void)x; (void)y; (void)w; (void)h;
    present_surface(screen);
}

void SDL_UpdateRects(SDL_Surface *screen, int numrects, SDL_Rect *rects)
{
    (void)numrects; (void)rects;
    present_surface(screen);
}