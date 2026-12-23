/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 */
#include "CGMapStyleEventLine.h"

extern const char s_099fcac0[] __asm__("s_099fcac0");
extern const char s_099fcac4[] __asm__("s_099fcac4");

extern "C" int sprintf(char *target, const char *format, ...);

void CGMapStyleEventLine::update(int isStyleChanged)
{
    if (isStyleChanged) {
        m_entries = 0;
        m_context->m_path.set(s_099fcac0, 3);
        m_context->m_path.setHash(m_name, 6);
        m_entryCount = m_context->m_properties.eventMarkers(m_context->m_path, &m_entries);
    }
    if (m_entries) {
        const SGMapStyleEventMarker *previous = m_marker;
        unsigned i = 0;
        m_marker = 0;
        for (; i < m_entryCount; i++) {
            if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                m_marker = &m_entries[i].m_marker;
                break;
            }
        }
        if (m_marker != previous && m_marker) {
            char name[20];
            m_frames = 0;
            sprintf(name, s_099fcac4, m_marker->m_images);
            m_context->m_path.set(s_099fcac0, 3);
            m_context->m_path.set(name, 6);
            m_frameCount = m_context->m_properties.animation(m_context->m_path, &m_frames);
        }
    } else {
        m_marker = 0;
    }
}
