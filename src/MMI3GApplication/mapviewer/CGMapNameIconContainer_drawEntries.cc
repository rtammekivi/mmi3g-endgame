/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN7CHBListI18SGMapNameIconEntryEixEi=0x0929c214 _ZN22CGMapNameIconContainer11drawEntriesEP20CGMapNameDrawContextiiPv=0x0929c2b4 */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameIconContainer.h"

class CGMapStyleContainerImages : public CGMapStylePOI {
public:
    virtual void draw(CGMapNameDrawContext *context, CGMapNameTarget *target, const SGMapNamePoint *position, int isEntry, int variant,
                      const SGMapNamePoint *entryPosition);
    virtual void icon15();
    virtual int texture(CGMapNameDrawContext *context, int index);
};

template <> SGMapNameIconEntry &CHBList<SGMapNameIconEntry>::operator[](int index);

static inline int isEmpty(const CGMapNameTarget &target) { return target.image() ? 0 : 1; }

void CGMapNameIconContainer::drawEntries(CGMapNameDrawContext *context, int pass, int index, void *target)
{
    if (m_188) {
        if (pass == 0) {
            for (int i = 0; i < m_entries.count(); i++) {
                if (m_entries[i].m_icon) {
                    m_entries[i].m_icon->release(context);
                    delete m_entries[i].m_icon;
                    m_entries[i].m_icon = 0;
                }
                if (!m_entries[i].m_icon)
                    m_entries[i].m_icon = createIcon(m_entries[i]);
                CGMapNameIcon *icon = m_entries[i].m_icon;
                icon->draw(context, 0, index == i, target);
            }
        } else if (pass == 1) {
            if (m_entries[0].m_style) {
                int texture = static_cast<CGMapStyleContainerImages *>(m_entries[0].m_style)->texture(context, 1);
                if (texture) {
                    float x = m_geoPosition.x();
                    float y = m_geoPosition.y();
                    m_target.setFace(new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x / m_faceScale, m_faceAnchor.m_y / m_faceScale, (int)target, 6, 0), 147);
                    context->addFace(static_cast<CGTexturedFace *>(m_target.image()));
                }
            }
        }
    } else if (pass == 0) {
        if (!m_target.image()) {
            CGMapStyleContainerImages *style = static_cast<CGMapStyleContainerImages *>(index >= 0 ? m_entries[index].m_style : m_entries[0].m_style);
            if (style) {
                SGMapNamePoint position;
                if (index >= 0) {
                    position.m_x = m_position.x() + m_entries[index].m_offset.x();
                    position.m_y = m_position.y() + m_entries[index].m_offset.y();
                }
                style->draw(context, &m_target, &m_position, index >= 0, 1, index >= 0 ? &position : 0);
            }
        }
    } else if (pass == 1) {
        if (isEmpty(m_target) && m_entries[0].m_style) {
            int texture = static_cast<CGMapStyleContainerImages *>(m_entries[0].m_style)->texture(context, 1);
            if (texture) {
                float x = m_geoPosition.x();
                float y = m_geoPosition.y();
                m_target.setFace(new CGTexturedFace(texture, m_faceScale, x, y, m_faceAnchor.m_x / m_faceScale, m_faceAnchor.m_y / m_faceScale, (int)target, 6, 0), 147);
                context->addFace(static_cast<CGTexturedFace *>(m_target.image()));
            }
        }
    }
}
