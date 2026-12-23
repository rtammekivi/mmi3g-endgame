/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK13SGMapNameSize=0x09270a44 */
#define MAPNAME_FILE "s_09a008a8"
#include "CHBTrace.h"
#include "CGMapNameIconWithText.h"

extern const CHBTraceInfo traceDraw __asm__("d_09d85d84");
extern const char nameFormat[] __asm__("s_09a008f8");

const char *iconNameText(const unsigned *name) __asm__("FUN_0929a3c0");

class CGMapPointContext;

class CGMapStyleImageInitializer {
public:
    CGMapStyleImageInitializer(CGMapPointContext *context, CGMapStyleTexture &texture, const SGMapNameSize &size);

private:
    int m_reserved[9];
};

class CGMapTextureManager : public CGMapNameTextureManager {
public:
    int allocate(const SGMapNameSize &size, CGMapStyleTexture &texture) __asm__("FUN_092b12b4");
    void initialize(CGMapStyleImageInitializer *initializer) __asm__("FUN_092b0a7c");
};

class CGMapTextSource {
public:
    virtual void text0();
    virtual void text1();
    virtual const unsigned *text();
};

struct SGMapTextRange {
    int m_0[24];
    int m_priority;
};

class CGMapTextImages {
public:
    virtual void images0();
    virtual void images1();
    virtual void images2();
    virtual void images3();
    virtual void images4();
    virtual void images5();
    virtual void images6();
    virtual void images7();
    virtual CGMapStyleTexture *iconTexture(CGMapNameDrawContext *context);
    virtual void images9();
    virtual void images10();
    virtual void drawText(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position, const unsigned *text,
                          const SGMapNameLabel *labels, unsigned char count, int isSelected);
    void addText(CGMapStyleImageInitializer *initializer, CGMapNameText *text, const SGMapNameLabel *labels, unsigned char count) __asm__("FUN_092784c4");

    CGMapPointContext *m_context;
    int m_8[3];
    SGMapTextRange *m_range;
};

void CGMapNameIconWithText::draw(CGMapNameDrawContext *const context, int pass, int, void *target)
{
    CHBTrace trace(&traceDraw);
    if (trace.isEnabled(8))
        trace.info(nameFormat, iconNameText(reinterpret_cast<CGMapTextSource *>(m_text)->text()), m_isWithoutFace);
    m_drawMode = pass;
    if (m_style) {
        if (pass == 0) {
            if (!m_target.image()) {
                SGMapNamePoint from;
                SGMapNamePoint to;
                SGMapNamePoint anchor;
                textBounds(&from, &to, &anchor);
                SGMapNamePoint origin = m_position - anchor;
                reinterpret_cast<CGMapTextImages *>(m_style)->drawText(context, &m_target, &origin, reinterpret_cast<CGMapTextSource *>(m_text)->text(),
                                                                     m_labels, m_labelCount, m_flag4);
            }
        }
        if (pass == 1) {
            if (!m_texture.m_texture && m_labelCount) {
                CGMapTextureManager *textures = static_cast<CGMapTextureManager *>(context->m_textures);
                CGMapNameRect rect;
                textRect(&rect);
                if (textures && textures->allocate(rect.m_size, m_texture) && m_texture.m_texture) {
                    CGMapStyleImageInitializer *initializer =
                        new CGMapStyleImageInitializer(reinterpret_cast<CGMapTextImages *>(m_style)->m_context, m_texture, rect.m_size);
                    if (initializer) {
                        reinterpret_cast<CGMapTextImages *>(m_style)->addText(initializer, m_text, m_labels, m_labelCount);
                        textures->initialize(initializer);
                    }
                }
            }
            if (!m_target.image() && m_texture.m_texture && (float)(unsigned short)m_texture.m_rect[2] != 0) {
                m_textLine = 0;
                m_textScale = 0;
                CGMapStyleTexture *icon = reinterpret_cast<CGMapTextImages *>(m_style)->iconTexture(context);
                if (icon) {
                    m_textLine = (unsigned short)icon->m_rect[3];
                    m_textScale = (m_textLine + 2) * m_faceScale * 0.5f;
                }
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                float priority = 0;
                if (reinterpret_cast<CGMapTextImages *>(m_style)->m_range)
                    priority = reinterpret_cast<CGMapTextImages *>(m_style)->m_range->m_priority / 65536.0f;
                CGMapNameTarget &face = m_target;
                face.setFace(new CGTexturedFace((int)&m_texture, m_faceScale, x, y, m_faceAnchor.m_x / m_faceScale,
                                                (m_faceAnchor.m_y + m_textScale) / m_faceScale, (int)target, priority, 0),
                             147);
                context->addFace(static_cast<CGTexturedFace *>(face.image()));
                if (icon) {
                    if (!face.isFace())
                        hbAssertFailed(177, mapNameFile);
                    CGTexturedFace *item = static_cast<CGTexturedFace *>(face.image());
                    if (item) {
                        item->m_4 = (int)icon;
                        item->m_12[0] = 1;
                        if (!icon->m_texture)
                            hbAssertFailed(532, mapNameFile);
                    }
                }
            }
        }
    }
}
