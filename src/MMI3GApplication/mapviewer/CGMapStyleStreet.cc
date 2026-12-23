/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CGMapStyleStreetC1EP17CGMapPointContextPKcii=0x092698f4 _ZN10CGMapStyleC2EP17CGMapPointContext=0x0926b9c8 _ZN16CGMapStyleStreet14acquireTextureEP17SGMapPointDrawing=0x0926a390 _ZN16CGMapStyleStreet14releaseTextureEP17SGMapPointDrawing=0x0926a2cc _ZN16CGMapStyleStreet8nameSizeEPKiR14SGMapStyleSizePii=0x0926a96c _ZTV16CGMapStyleStreet=0x099fadfc _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 _ZN17CGMapStyleTextureC1Ei=0x092afae4 */
#include "CGMapStyleStreet.h"

extern const SGMapLineStyles defaultLineStyles __asm__("d_09d83c50");

int hashName(const char *name, int length) __asm__("FUN_08d1dd98");

CGMapStyleStreet::CGMapStyleStreet(CGMapPointContext *context, const char *name, int index, int isIPD)
    : CGMapStyle(context), m_lineStyle(reinterpret_cast<CGMapLineDevice *>(context->m_device)->allocateLineStyle(defaultLineStyles)),
      m_lineCount(0), m_lines(0), m_line(0), m_primitiveCount(0), m_primitives(0), m_primitive(0), m_nameCount(0), m_names(0), m_name(0),
      m_selectedNameCount(0), m_selectedNames(0), m_selectedName(0), m_hash(hashName(name, -1)), m_texture(0), m_textureUsers(0),
      m_index(index), m_rule(0), m_isIPD(isIPD)
{
}

int CGMapStyleStreet::enableLine(int isEnabled)
{
    int isChanged = 0;
    if (m_isEnabled != isEnabled && m_line) {
        m_isEnabled = isEnabled;
        isChanged = 1;
        update(0, 0, 1, 0);
    }
    return isChanged;
}

CGMapStyleTexture *CGMapStyleStreet::acquireTexture(SGMapPointDrawing *drawing)
{
    const SGMapStreetName *style = m_name;
    if (((m_texture.m_texture == 0) & (style != 0)) != 0 && style->m_image) {
        int format = 0;
        CGMapStyleImage image;
        if (m_context->archive()->load(style->m_image, image, format)) {
            CGMapTextureManager *textures = drawing->m_textures;
            if (textures && textures->allocate(image.size(), m_texture) && m_texture.m_texture) {
                CGMapStyleImageInitializer *initializer = new CGMapStyleImageInitializer(m_context, m_texture, image.size());
                if (initializer) {
                    SGMapStylePosition position;
                    position.m_x = 0;
                    position.m_y = 0;
                    initializer->addImage(style->m_image, position);
                }
                textures->initialize(initializer);
            }
        }
    }
    m_textureUsers += m_texture.m_texture != 0;
    return m_texture.m_texture ? &m_texture : 0;
}

void CGMapStyleStreet::releaseTexture(SGMapPointDrawing *drawing)
{
    if (m_textureUsers) {
        m_textureUsers--;
        if (m_textureUsers == 0 && drawing->m_textures) {
            drawing->m_textures->release(m_texture);
            m_texture.m_texture = 0;
        }
    }
}
