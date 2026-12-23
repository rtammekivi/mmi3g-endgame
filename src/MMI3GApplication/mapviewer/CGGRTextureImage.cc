/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN16CGGRTextureImageC1Eiii=0x092cf0a0 */
#include "CGGMemTracker.h"
#include "CGGRTextureImage.h"

extern "C" {
void glGenTextures(int count, int *textures) __asm__("FUN_0804922c");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glPixelStorei(int name, int value) __asm__("FUN_08048e58");
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type, const void *pixels) __asm__("FUN_080490f8");
}

void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

extern CGGMemTracker memoryTracker __asm__("d_09d0b444");

enum {
    GL_UNPACK_ALIGNMENT = 0xcf5,
    GL_TEXTURE_2D = 0xde1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_ALPHA = 0x1906,
    GL_RGB = 0x1907,
    GL_RGBA = 0x1908,
    GL_REPLACE = 0x1e01,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_NEAREST = 0x2600,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_CLAMP_TO_EDGE = 0x812f
};

CGGRTextureImage::CGGRTextureImage(int isSmooth, int isRepeated, int isModulated)
    : m_texture(-1), m_width(0), m_height(0), m_isSmooth(isSmooth), m_isRepeated(isRepeated), m_isModulated(isModulated), m_hasAlpha(0), m_aspect(1)
{
}

void CGGRTextureImage::bind()
{
    if (m_texture != -1) {
        memoryTracker.setTexture(m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, m_isModulated ? GL_MODULATE : GL_REPLACE);
    }
}

void CGGRTextureImage::load(int width, int height, const void *pixels, int internalFormat, int format, int type)
{
    if (m_texture == -1)
        glGenTextures(1, &m_texture);
    bind();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, m_isSmooth ? GL_LINEAR : GL_NEAREST);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, m_isRepeated ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    memoryTracker.allocMglTexImage2D(0, internalFormat, width, height, 0, type);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, type, pixels);
    m_hasAlpha = format == GL_RGBA || format == GL_ALPHA;
    m_width = width;
    m_height = height;
    m_aspect = (float)width / (float)height;
}

void CGGRTextureImage::load(int width, int height, int hasAlpha, const void *pixels)
{
    if (hasAlpha == 1)
        load(width, height, pixels, GL_RGBA, GL_RGBA, GL_UNSIGNED_BYTE);
    else
        load(width, height, pixels, GL_RGB, GL_RGB, GL_UNSIGNED_BYTE);
}
