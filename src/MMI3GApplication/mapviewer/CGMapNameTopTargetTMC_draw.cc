/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 */
#define MAPNAME_FILE "s_09a005e0"
#include "CGMapNameTopTargetTMC.h"

struct SGMapTargetRange {
    int m_0[13];
    int m_priority;
    int m_56[4];
    int m_targetPriority;
};

class CGMapTargetImages {
public:
    virtual void images0();
    virtual void images1();
    virtual void images2();
    virtual void images3();
    virtual void images4();
    virtual void images5();
    virtual void images6();
    virtual void images7();
    virtual void drawMessage(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position);
    virtual int messageTexture(CGMapNameDrawContext *context);
    virtual void images10();
    virtual void images11();
    virtual void images12();
    virtual void images13();
    virtual void drawIcon(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position, int isFirst, int isAll);
    virtual int iconTexture(CGMapNameDrawContext *context, int isFirst);
    void drawTarget(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position, int id, int index, int isAll)
        __asm__("FUN_092758e0");

    int m_4[4];
    SGMapTargetRange *m_range;
};

class CGMapTargetTextures {
public:
    virtual void textures0();
    virtual void textures1();
    virtual void textures2();
    virtual void textures3();
    virtual void textures4();
    virtual void textures5();
    virtual void textures6();
    virtual void textures7();
    virtual void textures8();
    virtual void textures9();
    virtual void textures10();
    virtual void textures11();
    virtual void textures12();
    virtual void textures13();
    virtual void textures14();
    virtual int texture(CGMapNameDrawContext *context, int id, int index);
};

void CGMapNameTopTargetTMC::draw(CGMapNameDrawContext *context, int pass, int isAll, void *target)
{
    if (!m_style)
        return;
    if (pass == 0) {
        if (m_target.image())
            return;
        if (m_type <= 1)
            reinterpret_cast<CGMapTargetImages *>(m_style)->drawIcon(context, &m_target, &m_position, m_type == 0, isAll);
        if (m_type == 9)
            reinterpret_cast<CGMapTargetImages *>(m_style)->drawTarget(context, &m_target, &m_position, m_id, m_index, isAll);
        if (m_type == 10)
            reinterpret_cast<CGMapTargetImages *>(m_style)->drawMessage(context, &m_target, &m_position);
    }
    if (pass == 1) {
        if (m_target.image() || !m_style)
            return;
        if (m_type <= 1) {
            int texture = reinterpret_cast<CGMapTargetImages *>(m_style)->iconTexture(context, m_type == 0);
            if (texture) {
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                float priority = 0;
                if (reinterpret_cast<CGMapTargetImages *>(m_style)->m_range)
                    priority = reinterpret_cast<CGMapTargetImages *>(m_style)->m_range->m_priority / 65536.0f;
                CGMapNameTarget &face = m_target;
                face.setFace(new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, priority, 0), 147);
                context->addFace(static_cast<CGTexturedFace *>(face.image()));
            }
        }
        if (m_type == 9) {
            int texture = reinterpret_cast<CGMapTargetTextures *>(m_style)->texture(context, m_id, m_index);
            if (texture) {
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                float priority = 0;
                if (reinterpret_cast<CGMapTargetImages *>(m_style)->m_range)
                    priority = reinterpret_cast<CGMapTargetImages *>(m_style)->m_range->m_targetPriority / 65536.0f;
                CGMapNameTarget &face = m_target;
                face.setFace(new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, priority, 1), 147);
                context->addFace(static_cast<CGTexturedFace *>(face.image()));
            }
        }
        if (m_type == 10) {
            int texture = reinterpret_cast<CGMapTargetImages *>(m_style)->messageTexture(context);
            if (texture) {
                m_target.setLayout(1, 229);
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                CGMapNameTarget &face = m_target;
                face.setFace(new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x, m_faceAnchor.m_y, (int)target, 0, 0), 147);
                context->addFace(static_cast<CGTexturedFace *>(face.image()));
            }
        }
    }
}
