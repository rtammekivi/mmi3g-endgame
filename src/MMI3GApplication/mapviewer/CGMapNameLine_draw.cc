/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN14CGTexturedFaceC1Eifffffifffi=0x092ac304 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK13SGMapNameSize=0x09270a44 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"

extern const CHBTraceInfo traceDraw __asm__("d_09d85c44");
extern const char nameFormat[] __asm__("s_09a00134");
extern const char positionFormat[] __asm__("s_09a001b4");
extern const char scaleFormat[] __asm__("s_09a001e8");
extern const char tangentFormat[] __asm__("s_09a00218");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");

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

class CGMapLineImages : public CGMapStyleLineName {
public:
    void drawLetters(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNameLetter *letters, unsigned short count,
                     const SGMapNamePoint *center, int isAll) __asm__("FUN_09269be4");
    void addText(CGMapStyleImageInitializer *initializer, CGMapNameLineText *text, int isAll) __asm__("FUN_0926aa70");
};

void CGMapNameLine::draw(CGMapNameDrawContext *const context, int pass, int isAll, void *target)
{
    CHBTrace trace(&traceDraw);
    if (trace.isEnabled(8))
        trace.info(nameFormat, lineNameText(m_text->name()));
    m_mode = pass;
    SGMapNameLineElement *element;
    if (m_style && (element = m_elements) != 0) {
        do {
            if (pass == 0) {
                if (!element->m_target.image())
                    static_cast<CGMapLineImages *>(m_style)->drawLetters(context, &element->m_target, element->m_letters, m_text->m_length,
                                                                        &element->m_center, isAll);
            } else if (pass == 1) {
                if (!m_texture.m_texture) {
                    CGMapTextureManager *textures = static_cast<CGMapTextureManager *>(context->m_textures);
                    if (textures && textures->allocate(m_textSize, m_texture) && m_texture.m_texture) {
                        CGMapStyleImageInitializer *initializer =
                            new CGMapStyleImageInitializer((CGMapPointContext *)m_style->m_fonts, m_texture, m_textSize);
                        if (initializer) {
                            static_cast<CGMapLineImages *>(m_style)->addText(initializer, m_text, isAll);
                            textures->initialize(initializer);
                        }
                    }
                }
                CGMapNameTarget &face = element->m_target;
                if (!face.image() && m_texture.m_texture && (float)(unsigned short)m_texture.m_rect[2] != 0) {
                    if (trace.isEnabled(8)) {
                        trace.info(positionFormat, element->m_20.m_x, element->m_20.m_y);
                        trace.info(scaleFormat, m_scale, m_offsetY, m_baseline);
                        trace.info(tangentFormat, element->m_anchor.m_x, element->m_anchor.m_y);
                    }
                    if (m_style->m_font && m_style->m_font->isTextured()) {
                        SGMapNamePoint size;
                        SGMapNamePoint textAnchor;
                        SGMapNamePoint anchor;
                        m_style->textExtent(&size, &textAnchor, &anchor);
                        int offset = 0;
                        if (!size.isEmpty())
                            offset = anchor.y() - textAnchor.y();
                        offset -= m_36;
                        float x = element->m_20.x();
                        float y = element->m_20.y();
                        CGTexturedFace *item = new CGTexturedFace((int)&m_texture, m_scale, x, y, m_offsetY / m_scale, m_baseline / m_scale - m_36,
                                                                  (int)target, offset, 0);
                        if (item) {
                            item->setElement(element->m_tile, element->m_element);
                            face.setFace(item, 147);
                            context->addFace(static_cast<CGTexturedFace *>(face.image()));
                            CGMapStyleTexture *icon = m_style->iconTexture(context);
                            if (icon) {
                                if (!face.isFace())
                                    hbAssertFailed(167, mapNameFile);
                                CGTexturedFace *shown = static_cast<CGTexturedFace *>(face.image());
                                if (shown) {
                                    shown->m_4 = (int)icon;
                                    shown->m_12[0] = 0;
                                    if (!icon->m_texture)
                                        hbAssertFailed(541, mapNameFile);
                                }
                            }
                        }
                    } else {
                        float x = (element->m_20.x() + element->m_28.x()) * 0.5f;
                        float y = (element->m_20.y() + element->m_28.y()) * 0.5f;
                        CGTexturedFace *item = new CGTexturedFace((int)&m_texture, m_scale, x, y, m_offsetY / m_scale, m_baseline / m_scale,
                                                                  (int)target, 0,     element->m_anchor.m_x, element->m_anchor.m_y, 0);
                        if (item) {
                            item->setElement(element->m_tile, element->m_element);
                            face.setFace(item, 147);
                            context->addFace(static_cast<CGTexturedFace *>(face.image()));
                        }
                    }
                }
            }
            element = element->m_next;
        } while (element);
    }
}
