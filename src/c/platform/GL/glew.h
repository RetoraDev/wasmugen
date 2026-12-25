#ifndef MUGEN_GLEW_H
#define MUGEN_GLEW_H

#include <GL/gl.h>

#define GLEW_OK 0
#define GLEW_VERSION_2_0 1
#define GLEW_VERSION_3_0 0
#define GLEW_ARB_fragment_program 1
#define GLEW_ARB_texture_non_power_of_two 1
#define GLEW_ARB_texture_rg 0
#define GLEW_ARB_texture_float 0
#define GLEW_EXT_blend_logic_op 1
#define GLEW_EXT_framebuffer_object 1

#define glBindFramebufferEXT glBindFramebuffer
#define glBindRenderbufferEXT glBindRenderbuffer
#define glCheckFramebufferStatusEXT glCheckFramebufferStatus
#define glDeleteFramebuffersEXT glDeleteFramebuffers
#define glDeleteRenderbuffersEXT glDeleteRenderbuffers
#define glFramebufferRenderbufferEXT glFramebufferRenderbuffer
#define glFramebufferTexture2DEXT glFramebufferTexture2D
#define glGenFramebuffersEXT glGenFramebuffers
#define glGenRenderbuffersEXT glGenRenderbuffers
#define glRenderbufferStorageEXT glRenderbufferStorage
#define glGenerateMipmapEXT glGenerateMipmap
#define glBlendEquationEXT glBlendEquation
#define glBlendColorEXT glBlendColor

#endif /* MUGEN_GLEW_H */
