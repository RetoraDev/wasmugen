/* Stubs for the OpenGL renderer (glrender.c, gldetect.c, prim.c's GL half)
 * plus the GLEW function-pointer globals (normally filled by glewInit).
 * System render mode never enters these code paths — they exist to satisfy
 * the linker. */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>

#include "mugen.h"

unsigned char __GLEW_EXT_blend_logic_op = 0;

/* ---- GlTex helpers (glrender.c, 0x00479ca0-0x0047a1f0) ---- */
GlTex *GlTex_Create(void)                                   { return NULL; }
int    GlTex_Free(GlTex *tex)                               { (void)tex; return 0; }
int    GlTex_Init(GlTex *tex)                               { (void)tex; return 0; }
int    GlTex_Delete(GlTex *tex)                             { (void)tex; return 0; }
int    GlTex_Alloc(GlTex *tex, int w, int h)                { (void)tex;(void)w;(void)h; return 0; }
int    GlTex_Upload2D(int h, int bpp, GlTex *tex, const void *pixels, int w)
{ (void)h;(void)bpp;(void)tex;(void)pixels;(void)w; return 0; }
int    GlTex_UploadRGBA(int h, int w, GlTex *tex, const void *pixels)
{ (void)h;(void)w;(void)tex;(void)pixels; return 0; }
int    GlTex_Upload(GlTex *tex, int h, int ifmt, int w, int fmt, const void *pixels)
{ (void)tex;(void)h;(void)ifmt;(void)w;(void)fmt;(void)pixels; return 0; }
int    GlTex_Upload1D(GlTex *tex, int width, const void *pixels)
{ (void)tex;(void)width;(void)pixels; return 0; }
int    GlTex_AllocDepth(GlTex *tex)                         { (void)tex; return 0; }

/* ---- GlScreen (glrender.c) ---- */
int  GlScreen_Upload(int h, int w, const void *pixels)      { (void)h;(void)w;(void)pixels; return 0; }
void GlScreen_Draw(int w, int h)                            { (void)w;(void)h; }

/* ---- Gl misc (glrender.c) ---- */
unsigned int   Gl_TexBytes(unsigned int pixels, int fmt)    { (void)pixels;(void)fmt; return 0; }
unsigned char *Gl_Premultiply(int bytes, const unsigned char *src)
{ (void)bytes;(void)src; return NULL; }

/* ---- Gl_Init / Gl_Deinit / setup (glrender.c) ---- */
int  Gl_Init(int framebuffers)  { (void)framebuffers; return 0; }   /* failure: stays in System mode */
int  Gl_Deinit(void)            { return 0; }
int  Gl_SetupView(void)         { return 0; }
void Gl_ResetModelview(void)    { }

/* ---- Draw entry points (glrender.c) ---- */
void Gl_DrawQuadRgba(const PalFx *fx, GlTex *tex,
                     float x0, float y0, float x1, float y1,
                     float x2, float y2, float x3, float y3,
                     const DrawParams *dp)
{ (void)fx;(void)tex;(void)x0;(void)y0;(void)x1;(void)y1;(void)x2;(void)y2;(void)x3;(void)y3;(void)dp; }

void Gl_DrawQuadIndexed(const PalFx *fx, GlTex *tex, GlTex *pal,
                        float x0, float y0, float x1, float y1,
                        float x2, float y2, float x3, float y3,
                        const DrawParams *dp)
{ (void)fx;(void)tex;(void)pal;(void)x0;(void)y0;(void)x1;(void)y1;(void)x2;(void)y2;(void)x3;(void)y3;(void)dp; }

void Sprite_DrawGL(struct SpriteSet *set, int sprite, const DrawParams *dp)
{ (void)set;(void)sprite;(void)dp; }

void Gl_DrawSprite(int sprite, const DrawParams *dp, SpriteSet *set)
{ (void)sprite;(void)dp;(void)set; }

void Gl_ApplyClipRect(void) { }

void *Gl_Capture(void)                              { return NULL; }
unsigned char *Gl_ReadPixels(int w, int h)          { (void)w;(void)h; return NULL; }

/* ---- Vertex buffers (glrender.c) ---- */
GlTex *GlVbuf_Alloc(int depth, int w, int h)        { (void)depth;(void)w;(void)h; return NULL; }
int    GlVbuf_Bind(GlTex *vbuf)                     { (void)vbuf; return 0; }

/* ---- Present + framebuffers (glrender.c) ---- */
void Gl_Present(SpriteSet *set, int sprite, float x, float y, float w, float h)
{ (void)set;(void)sprite;(void)x;(void)y;(void)w;(void)h; }
void Gl_AttachFramebuffer(unsigned int texture, unsigned int depth)
{ (void)texture;(void)depth; }

/* ---- Shaders (glrender.c) ---- */
char *Gl_InsertDefines(const char *src, const char *defines)
{ (void)src;(void)defines; return NULL; }
int   Gl_LoadShader(const char **defines, GlProgram *prog, const char *name)
{ (void)defines;(void)prog;(void)name; return 0; }
int   Gl_LoadShaders(void)  { return 0; }

/* ---- gldetect.c ---- */
void Gl_DetectOffsets(void) { }

/* ---- GLEW function-pointer globals (normally filled by glewInit) ----
 * All NULL. Since System render mode never calls any of them, the
 * NULL pointers are never dereferenced. */
GlEnumFn                    __glewActiveTexture                 = NULL;
GlMultiTexCoord2fFn         __glewMultiTexCoord2f               = NULL;
GlMultiTexCoord4fFn         __glewMultiTexCoord4f               = NULL;
GlBlendColorFn              __glewBlendColor                    = NULL;
GlEnumFn                    __glewBlendEquation                 = NULL;
GlAttachShaderFn            __glewAttachShader                  = NULL;
GlUintFn                    __glewCompileShader                 = NULL;
GlCreateProgramFn           __glewCreateProgram                 = NULL;
GlCreateShaderFn            __glewCreateShader                  = NULL;
GlUintFn                    __glewDeleteProgram                 = NULL;
GlUintFn                    __glewDeleteShader                  = NULL;
GlGetInfoLogFn              __glewGetProgramInfoLog             = NULL;
GlGetObjectivFn             __glewGetProgramiv                  = NULL;
GlGetInfoLogFn              __glewGetShaderInfoLog              = NULL;
GlGetObjectivFn             __glewGetShaderiv                   = NULL;
GlGetUniformLocationFn      __glewGetUniformLocation            = NULL;
GlIsShaderFn                __glewIsShader                      = NULL;
GlUintFn                    __glewLinkProgram                   = NULL;
GlShaderSourceFn            __glewShaderSource                  = NULL;
GlUniform1fFn               __glewUniform1f                     = NULL;
GlUniform1iFn               __glewUniform1i                     = NULL;
GlUniform2fFn               __glewUniform2f                     = NULL;
GlUniform3fFn               __glewUniform3f                     = NULL;
GlUintFn                    __glewUseProgram                    = NULL;
GlBindFramebufferFn         __glewBindFramebufferEXT            = NULL;
GlBindFramebufferFn         __glewBindRenderbufferEXT           = NULL;
GlCheckFramebufferStatusFn  __glewCheckFramebufferStatusEXT     = NULL;
GlGenDeleteFn               __glewDeleteRenderbuffersEXT        = NULL;
GlFramebufferRenderbufferFn __glewFramebufferRenderbufferEXT    = NULL;
GlFramebufferTexture2DFn    __glewFramebufferTexture2DEXT       = NULL;
GlGenDeleteFn               __glewGenFramebuffersEXT            = NULL;
GlGenDeleteFn               __glewGenRenderbuffersEXT           = NULL;
GlRenderbufferStorageFn     __glewRenderbufferStorageEXT        = NULL;