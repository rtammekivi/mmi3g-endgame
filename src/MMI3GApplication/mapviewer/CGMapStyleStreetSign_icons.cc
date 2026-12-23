/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZNK20CGMapStyleProperties9roadIconsERK14CGMapStylePathPPK18SGMapStyleRoadIcon=0x08d1cf40 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN13CGNameOutlineC1Ev=0x08cfc1a0 */
#include "CGMapStyleStreetSign.h"

extern const char s_099fcf28[] __asm__("s_099fcf28");

void CGMapStyleRoadSign::selectEntry()
{
    if (m_scale == (unsigned)-1 || m_context->m_colorScheme != m_colorScheme || m_context->m_variant != m_variant) {
        m_context->m_path.set(s_099fcf28, 3);
        m_context->m_path.set(s_099fcf28, 5);
        m_context->m_path.setHash(m_type, 6);
        m_entries = 0;
        m_entryCount = m_context->m_properties.roadIcons(m_context->m_path, (const SGMapStyleRoadIcon **)&m_entries);
        m_colorScheme = m_context->m_colorScheme;
        m_variant = m_context->m_variant;
        m_scale = (unsigned)-1;
    }
    if (m_entries) {
        if (m_context->m_scale != m_scale) {
            unsigned i = 0;
            m_icons = 0;
            for (; i < m_entryCount; i++) {
                if (m_context->m_scale >= m_entries[i].m_from && m_context->m_scale <= m_entries[i].m_to) {
                    m_icons = m_entries[i].m_icons;
                    break;
                }
            }
            m_scale = m_context->m_scale;
        }
    } else {
        m_icons = 0;
    }
}

int CGMapStyleRoadSign::iconForText(const unsigned *text)
{
    int result = -1;
    if ((m_icons && text) != 0) {
        int lastFont = -1;
        unsigned i = 0;
        const CGMapFont *font = 0;
        CScreenRect bounds(CScreenPoint(0, 0), CScreenSize(0, 0));
        CGNameOutline outline;
        for (; i < IconCount && m_icons[i].m_icon; i++) {
            if (m_icons[i].m_font != lastFont) {
                lastFont = m_icons[i].m_font;
                font = m_context->font(lastFont);
                if (font) {
                    outline.setFont(font);
                    outline.measure(text, 1000, &bounds, 0, 0);
                }
            }
            if (font && bounds.m_size.m_width <= m_icons[i].m_textSize.m_width) {
                result = i;
                break;
            }
        }
    }
    return result;
}

int CGMapStyleRoadSign::iconSize(const unsigned *text, SGMapStyleIconSize *size, SGMapStylePosition *textPosition)
{
    int result = NoIcon;
    selectEntry();
    if (m_icons) {
        int index = iconForText(text);
        if (index >= 0) {
            const SGMapStylePosition &from = m_icons[index].m_textPosition;
            textPosition->m_x = from.m_x;
            textPosition->m_y = from.m_y;
            size->m_width = 0;
            size->m_height = 0;
            CGMapNameIcon *icon = m_context->icon(m_icons[index].m_icon);
            if (icon) {
                size->m_width = icon->width();
                size->m_height = icon->height();
            }
            result = (unsigned char)index;
        }
    }
    return result;
}
