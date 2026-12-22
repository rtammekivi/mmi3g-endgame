/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN18CGMapJVArrowColorsC1Ev=0x080c00dc */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

static const float FixedUnit = 1.0f / 65536.0f;

struct CGMapArrowEntry {
    int m_width;
    int m_length;
    int m_borderWidth;
    unsigned m_colors[5];
    unsigned m_arrowLength;
    unsigned m_arrowWidth;
};

struct CGMapArrowEntryOld {
    int m_width;
    int m_length;
    int m_borderWidth;
    unsigned m_colors[5];
};

int findArrow(const CGMapStyleTable *table, const CGMapStyleKey &key, const CGMapArrowEntry **entry)
    __asm__("FUN_08d1caf8");
int findArrow(const CGMapStyleTable *table, const CGMapStyleKey &key, const CGMapArrowEntryOld **entry)
    __asm__("FUN_08d1cb44");
void arrowColorToFloats(unsigned color, float *components) __asm__("FUN_080c0190");

CGMapJVArrowColors::CGMapJVArrowColors()
{
    m_width = 0.7f;
    m_length = 1.8f;
    m_colors[0].m_red = 0.537f;
    m_colors[0].m_green = 0.894f;
    m_colors[0].m_blue = 0.882f;
    m_colors[0].m_alpha = 1.0f;
    m_colors[1].m_red = 0.11f;
    m_colors[1].m_green = 0.482f;
    m_colors[1].m_blue = 0.855f;
    m_colors[1].m_alpha = 1.0f;
    m_colors[2].m_red = 1.0f;
    m_colors[2].m_green = 1.0f;
    m_colors[2].m_blue = 0.0f;
    m_colors[2].m_alpha = 1.0f;
    m_colors[3].m_red = 1.0f;
    m_colors[3].m_green = 0.0f;
    m_colors[3].m_blue = 0.0f;
    m_colors[3].m_alpha = 1.0f;
    m_colors[4].m_red = 0.3f;
    m_colors[4].m_green = 0.3f;
    m_colors[4].m_blue = 0.3f;
    m_colors[4].m_alpha = 0.3f;
    m_borderWidth = 1.5f;
}

void arrowColorToFloats(unsigned color, float *components)
{
    if (components) {
        *components = ((color >> 16) & 0xff) / 255.0f;
        components++;
        *components = ((color >> 8) & 0xff) / 255.0f;
        components++;
        *components = (color & 0xff) / 255.0f;
        components++;
        *components = (color >> 24) / 255.0f;
    }
}

void CGMapJVArrowStyle::load(const CGMapStyleKey &key, const CGMapStyleTable *table)
{
    m_isDefault = 0;
    const CGMapArrowEntry *entry = 0;
    if (findArrow(table, key, &entry) && entry) {
        arrowColorToFloats(entry->m_colors[0], &m_colors.m_colors[0].m_red);
        arrowColorToFloats(entry->m_colors[1], &m_colors.m_colors[1].m_red);
        arrowColorToFloats(entry->m_colors[2], &m_colors.m_colors[2].m_red);
        arrowColorToFloats(entry->m_colors[3], &m_colors.m_colors[3].m_red);
        arrowColorToFloats(entry->m_colors[4], &m_colors.m_colors[4].m_red);
        m_colors.m_width = entry->m_width * FixedUnit;
        m_colors.m_length = entry->m_length * FixedUnit;
        m_colors.m_borderWidth = entry->m_borderWidth * FixedUnit;
        m_arrowWidth = entry->m_arrowWidth * FixedUnit;
        m_arrowLength = entry->m_arrowLength * FixedUnit;
    } else {
        const CGMapArrowEntryOld *oldEntry = 0;
        if (findArrow(table, key, &oldEntry) && oldEntry) {
            arrowColorToFloats(oldEntry->m_colors[0], &m_colors.m_colors[0].m_red);
            arrowColorToFloats(oldEntry->m_colors[1], &m_colors.m_colors[1].m_red);
            arrowColorToFloats(oldEntry->m_colors[2], &m_colors.m_colors[2].m_red);
            arrowColorToFloats(oldEntry->m_colors[3], &m_colors.m_colors[3].m_red);
            arrowColorToFloats(oldEntry->m_colors[4], &m_colors.m_colors[4].m_red);
            m_colors.m_width = oldEntry->m_width * FixedUnit;
            m_colors.m_length = oldEntry->m_length * FixedUnit;
            m_colors.m_borderWidth = oldEntry->m_borderWidth * FixedUnit;
            m_arrowLength = m_colors.m_width > m_colors.m_length ? m_colors.m_width : m_colors.m_length;
            m_arrowWidth = m_arrowLength;
        }
    }
}
