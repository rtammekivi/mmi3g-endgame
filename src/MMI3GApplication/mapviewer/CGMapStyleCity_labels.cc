/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGNameOutlineC1Ev=0x08cfc1a0 _ZN11CScreenRectC1Ev=0x080bbd60 */
#include "CGMapStyleOutline.h"
#include "CGMapStyleCity.h"

struct SGMapTextRange {
    unsigned short m_first;
    unsigned short m_last;
};

struct SGMapCityLabel {
    unsigned short m_first;
    unsigned short m_last;
    CScreenPoint m_position;
    CScreenRect m_area;
};

unsigned splitText(const unsigned *text, SGMapTextRange *ranges, unsigned maximalCount) __asm__("FUN_0935c318");

unsigned CGMapStyleCity::layoutLabels(int, const unsigned *text, unsigned length, SGMapCityLabel *labels, unsigned char maximalCount)
{
    unsigned count = 0;
    int hasText = text != 0;
    int hasLabels = labels != 0;
    if (hasText & hasLabels && m_entry) {
        const CGMapFont *font = m_context->font(m_entry->m_font);
        if (m_entry->m_effect == 4) {
            const CGMapFont *outlineFont = m_context->font(m_entry->m_outlineFont);
            if (outlineFont)
                font = outlineFont;
        }
        if (font) {
            int marginWidth = 0;
            int marginHeight = 0;
            if (m_entry->m_effect) {
                marginWidth = m_entry->m_effectOffset.m_x * 2;
                marginHeight = m_entry->m_effectOffset.m_y * 2;
            }
            CGNameOutline outline;
            CScreenRect area;
            outline.setFont(font);
            outline.setBorder(0, 16);
            outline.measure(text, length, &area, 0, 0);
            area.setWidth(area.m_size.m_width + marginWidth);
            area.setHeight(area.m_size.m_height + marginHeight);
            SGMapTextRange ranges[10];
            ranges[0].m_first = 0;
            int isPlaced = labels != 0;
            int isSplittable = maximalCount > 1;
            if (isPlaced & isSplittable && (unsigned)area.m_size.m_width > 80) {
                count = splitText(text, ranges, maximalCount);
                if (count > 1) {
                    unsigned char i = 0;
                    do {
                        SGMapCityLabel &label = labels[i];
                        label.m_last = ranges[i].m_last;
                        label.m_first = ranges[i].m_first;
                        CScreenRect lineArea;
                        outline.measure(text + label.m_first, label.m_last - label.m_first + 1, &lineArea, 0, 0);
                        CScreenSize &size = lineArea.m_size;
                        size.m_width += marginWidth;
                        lineArea.normalize();
                        size.m_height += marginHeight;
                        lineArea.normalize();
                        label.m_area = lineArea;
                        i++;
                    } while (i < count);
                    return count;
                }
            }
            if (count == 0) {
                labels->m_first = 0;
                labels->m_last = length - 1;
            } else {
                labels->m_last = ranges[0].m_last;
                labels->m_first = ranges[0].m_first;
            }
            labels->m_area = area;
            count = 1;
        }
    }
    return count;
}
