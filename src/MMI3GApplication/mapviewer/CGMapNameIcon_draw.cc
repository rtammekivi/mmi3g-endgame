/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifffi=0x092ac304 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameIcon.h"

class CGMapStyleIconImages : public CGMapStylePOI {
public:
    virtual void draw(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position, int isAll, int, int);
    virtual void icon15();
    virtual int texture(CGMapNameDrawContext *context, int index);
};

float sineOf(short angle) __asm__("FUN_08cf94bc");
float cosineOf(short angle) __asm__("FUN_08cf950c");

void CGMapNameIcon::draw(CGMapNameDrawContext *const context, int pass, int isAll, void *target)
{
    if (!m_style)
        return;
    m_drawMode = pass;
    if (pass == 0) {
        if (!m_target.image())
            static_cast<CGMapStyleIconImages *>(m_style)->draw(context, &m_target, &m_position, isAll, 0, 0);
    }
    if (pass == 1 && !m_target.image()) {
        int texture = static_cast<CGMapStyleIconImages *>(m_style)->texture(context, 0);
        if (texture) {
            CGTexturedFace *face;
            if (m_layer >= 0) {
                float sine = sineOf(-m_layer);
                float cosine = cosineOf(-m_layer);
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                float priority = 0;
                if (m_style->m_range)
                    priority = m_style->m_range->m_priority / 65536.0f;
                face = new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, priority, sine, cosine, 0);
                if (face)
                    face->m_kind = CGTexturedFace::KindRotated;
            } else {
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                float priority = 0;
                if (m_style->m_range)
                    priority = m_style->m_range->m_priority / 65536.0f;
                face = new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, priority, 0);
            }
            m_target.setLayout(m_style->layout(), 229);
            m_target.setFace(face, 147);
            context->addFace(static_cast<CGTexturedFace *>(m_target.image()));
        }
    }
}
