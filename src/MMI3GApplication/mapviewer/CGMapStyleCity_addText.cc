/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGNameOutlineC1Ev=0x08cfc1a0 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CGMapStyleOutline.h"
#include "CGMapStyleCity.h"
#include "CGNamingText.h"

struct SGMapCityLabel {
    unsigned short m_first;
    unsigned short m_last;
    CScreenPoint m_position;
    CScreenRect m_area;
};

static inline CScreenPoint positionOf(int x, int y) { return CScreenPoint(x, y); }
static inline CScreenRect areaOf(const CScreenPoint &p) { return CScreenRect(p, CScreenSize(1000, 100)); }
static inline unsigned toRgb(unsigned color)
{
    return color & 0xffffff;
}

static inline unsigned toShortColor(unsigned color)
{
    return (color >> 16 & 0xf0) | (color & 0xf000) >> 4 | (color & 0xf0) << 8;
}

void CGMapStyleCity::addText(CGMapStyleImageInitializer *const initializer, const CGNamingText &text, const SGMapCityLabel *labels,
                             unsigned char count)
{
    if (!m_entry)
        return;
    const CGMapFont *font = m_context->font(m_entry->m_font);
    if (font && text.text() && labels) {
        CGNameOutline outline;
        int effect = m_entry->m_effect;
        const CGMapFont *plainFont = font;
        unsigned color = m_entry->m_color;
        unsigned effectColor = m_entry->m_effectColor;
        if (effect == 4) {
            const CGMapFont *outlineFont = m_context->font(m_entry->m_outlineFont);
            if (outlineFont) {
                unsigned swapped = effectColor;
                effectColor = color;
                color = swapped;
                font = outlineFont;
            }
        }
        outline.setFont(font);
        outline.setBorder(0, 16);
        unsigned background = toShortColor(effect ? toRgb(m_entry->m_effectColor) : toRgb(m_entry->m_color));
        initializer->setBackground(background << 16 | background);
        initializer->setText(text);
        int width = m_entry->m_effectOffset.m_x;
        int height = m_entry->m_effectOffset.m_y;
        int hasEffect = effect != 0;
        int isShifted = effect != 4;
        if (hasEffect & isShifted) {
            CScreenPoint offsets[4] = { CScreenPoint(-width, effect == 1 ? -height : 0), CScreenPoint(effect == 1 ? -width : 0, height),
                                        CScreenPoint(width, effect == 1 ? height : 0), CScreenPoint(effect == 1 ? width : 0, -height) };
            if (effect == 3)
                offsets[0] = CScreenPoint(width, height);
            unsigned char i = 0;
            int top = labels[0].m_position.m_y;
            for (; i < count; i++) {
                signed char j = effect == 3 ? 1 : 4;
                int y = labels[i].m_position.m_y + height - top;
                for (j--; j >= 0; j--) {
                    CScreenRect area(CScreenPoint(width, y) + offsets[j], CScreenSize(1000, 100));
                    initializer->addText(font, effectColor, area, 0, 32, labels[i].m_first, labels[i].m_last, 1);
                }
            }
        }
        int top = labels[0].m_position.m_y;
        unsigned char i;
        for (i = 0; i < count; i++) {
            CScreenRect area(areaOf(CScreenPoint(width, labels[i].m_position.m_y + height - top)));
            initializer->addText(font, color, area, 0, 32, labels[i].m_first, labels[i].m_last, 1);
        }
        if (effect == 4) {
            i = 0;
            if (plainFont) {
                for (; i < count; i++)
                    initializer->addOutline(plainFont, effectColor, 1);
            }
        }
    }
}
