/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN20CGTextureInitializerC2Ev=0x092a60fc _ZN27CGNamingTexturedInitializerC1EP19CGNamingImageLoaderRK15SGNamingTextureRK11CScreenSize=0x09270a44 _ZTV27CGNamingTexturedInitializer=0x099fc164 _ZN12CGNamingTextC2Ev=0x0927def0 _ZTV18CGNamingTextBufferILj10EE=0x099fd784 _ZTV18CGNamingTextBufferILj50EE=0x099fd79c _ZTV18CGNamingTextBufferILj80EE=0x099fd76c _ZN11CScreenRectC1Ev=0x080bbd60 __movstrSI12_i4=0x0804d180 */
#include "CGNamingTexturedInitializer.h"

extern const char initializerFile[] __asm__("s_099fc178");

CGNamingTexturedInitializer::CGNamingTexturedInitializer(CGNamingImageLoader *loader, const SGNamingTexture &texture,
                                                         const CScreenSize &size)
    : m_loader(loader), m_texture(texture), m_size(size), m_images(0), m_text(0)
{
}

void CGNamingTexturedInitializer::setText(const CGNamingText &text)
{
    if (m_text)
        hbAssertFailed(50, initializerFile);
    if (!m_text) {
        CGNamingText *copy;
        if (text.length() > 48)
            copy = new CGNamingTextBuffer<LongTextCapacity>;
        else if (text.length() > 8)
            copy = new CGNamingTextBuffer<MediumTextCapacity>;
        else
            copy = new CGNamingTextBuffer<ShortTextCapacity>;
        if (copy) {
            copy->copy(text);
            m_text = copy;
        }
    }
}

SGNamingImage *CGNamingTexturedInitializer::appendImage()
{
    SGNamingImage *image = 0;
    if (!m_images) {
        m_images = new SGNamingImage;
        image = m_images;
    } else {
        SGNamingImage *last = m_images;
        while (last->m_next)
            last = last->m_next;
        last->m_next = new SGNamingImage;
        image = last->m_next;
    }
    return image;
}
