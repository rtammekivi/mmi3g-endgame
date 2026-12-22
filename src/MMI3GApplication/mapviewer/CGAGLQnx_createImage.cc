/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CGAGLQnx11createImageEiiiPKv=0x08d07f90 _Znwj=0x0807e738 _ZN12CGGRImageOGLC1EiiPKvi=0x08d0afb0 _ZN12CGGRImageQnxC1EiiPKvi=0x08d0f7cc */
#include "CGAGLQnx.h"

class CGImage {
public:
    virtual ~CGImage();
};

class CGGRImageOGL : public CGImage {
public:
    CGGRImageOGL(int width, int height, const void *data, int format) __asm__("FUN_08d0afb0");

private:
    int m_4[13];
};

class CGGRImageQnx : public CGImage {
public:
    CGGRImageQnx(int width, int height, const void *data, int format) __asm__("FUN_08d0f7cc");

private:
    int m_4[29];
};

CGImage *CGAGLQnx::createImage(int width, int height, int format, const void *data)
{
    if (m_isOpenGL)
        return new CGGRImageOGL(width, height, data, format);
    return new CGGRImageQnx(width, height, data, format);
}
