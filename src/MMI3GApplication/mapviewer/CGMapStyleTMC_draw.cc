/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CGNameColorC1Effff=0x08cf9324 */
#include "CGMapStyleTMC.h"

extern const char s_099fcd90[] __asm__("s_099fcd90");
extern const char s_099fcd98[] __asm__("s_099fcd98");

extern "C" int sprintf(char *target, const char *format, ...);

inline int CGMapStyleTMC::drawSelected(CGMapDrawContext *context, const CGNamePoint &position,
                                       const CGNamePoint &offset, const CGNameColor &color)
{
    CGMapNameIcon *selected = m_context->m_images->icon(m_entry->m_selectedIcon, context);
    if (selected)
        context->drawImage(selected, CGNameColor(0), CGMapSelectedIconPosition(position, m_entry->m_selectedAnchor),
                           0.0f, offset, color);
    return !(m_entry->m_flags >> 1 & 1);
}

void CGMapStyleTMC::draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position,
                         int isOnRoute, int isSelected)
{
    selectEntry();
    if (m_entry) {
        int isColored = m_isAlwaysColored && !m_context->m_isMonochrome ? 1 : isOnRoute;
        const SGMapStyleAnimationFrame *frames = 0;
        unsigned frameCount = 0;
        if (isSelected) {
            char name[28];
            sprintf(name, s_099fcd90, m_entry->m_animation);
            m_context->m_path.set(name, 6);
            frameCount = m_context->m_properties.animation(m_context->m_path, &frames);
        }
        if (frames) {
            unsigned key = isColored ? m_entry->m_icon : m_entry->m_grayIcon;
            SGMapSelectableAnchor anchor(isColored ? m_entry->m_anchor : m_entry->m_grayAnchor);
            if (m_entry->m_selectedIcon) {
                key = m_entry->m_selectedIcon;
                anchor.m_x = m_entry->m_selectedAnchor.m_x;
                anchor.m_y = m_entry->m_selectedAnchor.m_y;
            }
            SGMapStylePosition none(0, 0);
            drawAnimated(context, position, result, frames, frameCount, key, anchor, 0, none, 0, 0, 0);
        } else {
            CGMapNameIcon *icon = m_context->m_images->icon(isColored ? m_entry->m_icon : m_entry->m_grayIcon, context);
            if (icon) {
                CGMapDrawTarget *target = context->begin(m_context->m_layerTable.layer(!isOnRoute));
                if (target) {
                    CGNamePoint offset(0, 0);
                    CGNameColor color(0.0f, 0.0f, 0.0f, 0.5f);
                    if (m_shadow && *m_shadow && (m_entry->m_flags & 1)) {
                        const int *words = (*m_shadow)->m_words;
                        offset.m_x = words[0];
                        offset.m_y = words[1];
                        color = CGNameColor((*m_shadow)->m_words[2]);
                    }
                    if (!(isSelected && m_entry->m_selectedIcon && drawSelected(context, position, offset, color))) {
                        const SGMapStylePosition &anchor = isColored ? m_entry->m_anchor : m_entry->m_grayAnchor;
                        context->drawImage(icon, CGNameColor(0), relativeTo(position, anchor), 0.0f, offset, color);
                    }
                    context->end();
                    result.attachImage(target, s_099fcd98);
                }
            }
        }
    }
}
