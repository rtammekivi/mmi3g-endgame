/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 */
#include "CGMapStyleManeuver.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceManeuverTexture __asm__("d_09d856d0");

CGMapStyleTexture *CGMapStyleManeuver::acquireTexture(SGMapPointDrawing *drawing)
{
    CHBTrace trace(&traceManeuverTexture);
    if (!m_isIconShown)
        return 0;
    if (!m_texture.m_texture) {
        CGMapStyleImage image;
        SGMapStylePosition position;
        int format = 0;
        if (m_icon && m_icon->m_key && m_context->archive()->load(m_icon->m_key, image, format)) {
            const SGMapStyleSize &size = image.size();
            if (size.m_width && size.m_height) {
                CGMapTextureManager *textures = drawing->m_textures;
                if (textures && textures->allocate(size, m_texture) && m_texture.m_texture) {
                    CGMapStyleImageInitializer *initializer =
                        new CGMapStyleImageInitializer(m_context, m_texture, image.size());
                    if (initializer) {
                        position.m_x = 0;
                        position.m_y = 0;
                        initializer->addImage(m_icon->m_key, position);
                        textures->initialize(initializer);
                    }
                }
            }
        }
    }
    m_textureUsers += m_texture.m_texture != 0;
    return m_texture.m_texture ? &m_texture : 0;
}

void CGMapStyleManeuver::releaseTexture(SGMapPointDrawing *drawing)
{
    if (m_textureUsers) {
        m_textureUsers--;
        if (m_textureUsers == 0 && drawing->m_textures) {
            drawing->m_textures->release(m_texture);
            m_texture.m_texture = 0;
        }
    }
}
