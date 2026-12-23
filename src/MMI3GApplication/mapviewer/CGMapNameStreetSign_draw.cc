/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR16CGMapNameTextureRK13SGMapNameSize=0x09270a44 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CGMapNameStreetSign.h"

class CGMapPointContext;

class CGMapStyleImageInitializer {
public:
    CGMapStyleImageInitializer(CGMapPointContext *context, CGMapNameTexture &texture, const SGMapNameSize &size);

private:
    int m_reserved[9];
};

class CGMapTextureManager : public CGMapNameTextureManager {
public:
    int allocate(const SGMapNameSize &size, CGMapNameTexture &texture) __asm__("FUN_092b12b4");
    void initialize(CGMapStyleImageInitializer *initializer) __asm__("FUN_092b0a7c");
};

struct SGMapSignRange {
    int m_0[9];
    int m_priority;
};

class CGMapSignImages : public CGMapSignStyle {
public:
    void addImages(CGMapStyleImageInitializer *initializer, CGMapSignShape *shape, unsigned char variant) __asm__("FUN_0927b2c0");
    void *createImage(const unsigned *text, CGMapNameDrawContext *context, const SGMapNamePoint &position, unsigned char variant)
        __asm__("FUN_0927b4d4");

    CGMapPointContext *m_context;
    int m_8[3];
    SGMapSignRange *m_range;
};

void CGMapNameStreetSign::draw(CGMapNameDrawContext *context, int pass, int, void *target)
{
    if (!m_style)
        return;
    if (pass == 1) {
        if (!m_texture.m_texture) {
            CGMapTextureManager *textures = static_cast<CGMapTextureManager *>(context->m_textures);
            if (textures && textures->allocate(m_size, m_texture) && m_texture.m_texture) {
                CGMapStyleImageInitializer *initializer = new CGMapStyleImageInitializer(static_cast<CGMapSignImages *>(m_style)->m_context, m_texture, m_size);
                if (initializer) {
                    static_cast<CGMapSignImages *>(m_style)->addImages(initializer, m_shape, m_variant);
                    textures->initialize(initializer);
                }
            }
        }
        if (!m_texture.m_texture)
            return;
        for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
            if (!sign->m_face)
                sign->m_face = new SGMapNameFace;
            SGMapNameFace *item = sign->m_face;
            if (item && !item->m_face && (float)m_texture.m_width != 0) {
                float x = sign->m_geoPosition.x();
                float y = sign->m_geoPosition.y();
                float priority = 0;
                if (static_cast<CGMapSignImages *>(m_style)->m_range)
                    priority = static_cast<CGMapSignImages *>(m_style)->m_range->m_priority / 65536.0f;
                item->m_face = new CGTexturedFace((int)&m_texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, priority, 0);
                if (sign->m_face->m_face) {
                    context->addFace(sign->m_face->m_face);
                    sign->m_face->m_face->setElement(sign->m_tile, sign->m_element);
                }
            }
        }
    }
    if (pass == 0) {
        for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
            if (!sign->m_image)
                sign->m_image = static_cast<CGMapSignImages *>(m_style)->createImage(m_shape->text(), context, sign->m_position, m_variant);
        }
    }
}
