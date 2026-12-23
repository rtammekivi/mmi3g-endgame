/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CGNameColorC1Effff=0x08cf9324 _ZN26CGMapStyleImageInitializerC1EP19CGMapLandmarkSourceR17CGMapStyleTextureRK14SGMapNamePoint=0x09270a44 */
#define MAPNAME_FILE "s_09a00b90"
#include "CGMapNameLandmarkPOI.h"
#include "CGMapDrawContext.h"

class CGMapStyleImageInitializer {
public:
    CGMapStyleImageInitializer(CGMapLandmarkSource *source, CGMapStyleTexture &texture, const SGMapNamePoint &size);
    void addImage(unsigned id, const SGMapNamePoint &position) __asm__("FUN_09271134");

private:
    int m_reserved[9];
};

class CGMapTextureManager : public CGMapNameTextureManager {
public:
    int allocate(const SGMapNamePoint &size, CGMapStyleTexture &texture) __asm__("FUN_092b12b4");
    void initialize(CGMapStyleImageInitializer *initializer) __asm__("FUN_092b0a7c");
};

static inline const CGNamePoint &pointOf(const SGMapNamePoint &point)
{
    return reinterpret_cast<const CGNamePoint &>(point);
}

void CGMapNameLandmarkPOI::draw(CGMapNameDrawContext *context, int pass, int, void *target)
{
    if (!m_style || !m_store)
        return;
    m_drawMode = pass;
    if (pass == 0) {
        if (m_target.image())
            return;
        int image = m_store->texture(m_landmark, context);
        if (!image)
            return;
        CGMapDrawContext *painter = reinterpret_cast<CGMapDrawContext *>(context);
        CGMapDrawTarget *drawing = painter->begin(0);
        if (!drawing)
            return;
        CGNamePoint center(0, 0);
        CGNameColor background(0, 0, 0, 0.5f);
        SGMapNamePoint size;
        SGMapNamePoint anchor;
        updateBounds(&size, &anchor);
        painter->drawImage(reinterpret_cast<class CGMapNameIcon *>(image), CGNameColor(0),
                           pointOf(m_position - anchor), 0, center, background);
        painter->end();
        m_target.setImage(drawing, 137);
    }
    if (pass == 1 && !m_target.image()) {
        SGMapNamePoint size;
        SGMapNamePoint anchor;
        updateBounds(&size, &anchor);
        CGMapTextureManager *textures = static_cast<CGMapTextureManager *>(context->m_textures);
        if (textures && textures->allocate(size, m_texture) && m_texture.m_texture) {
            CGMapStyleImageInitializer *initializer = new CGMapStyleImageInitializer(m_store, m_texture, size);
            if (initializer) {
                initializer->addImage(m_landmark, SGMapNamePoint());
                textures->initialize(initializer);
                m_target.setFace(new CGTexturedFace((int)&m_texture, m_faceScale, m_geoPosition.x(), m_geoPosition.y(), m_faceAnchor.m_x,
                                                    m_faceAnchor.m_y, (int)target, 6, 0),
                                 147);
                context->addFace(static_cast<CGTexturedFace *>(m_target.image()));
            }
        }
    }
}
