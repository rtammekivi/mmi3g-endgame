/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CGAGLQnx11createImageEiiiPKv=0x08d07f90 _Znwj=0x0807e738 _ZN12CGGRImageOGLC1EiiP13CGImageSourcei=0x08d0afb0 _ZN12CGGRImageQnxC1EiiP13CGImageSourcei=0x08d0f7cc _ZN8CGAGLQnx11createImageEiiiP13CGImageSource=0x08d07f90 */
#include "CGAGLQnx.h"

CGImage *CGAGLQnx::createImage(int width, int height, int id, CGImageSource *source)
{
    if (m_isOpenGL)
        return new CGGRImageOGL(width, height, source, id);
    return new CGGRImageQnx(width, height, source, id);
}
