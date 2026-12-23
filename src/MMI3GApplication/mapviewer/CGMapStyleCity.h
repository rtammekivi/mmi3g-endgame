#ifndef CGMAPSTYLECITY_H
#define CGMAPSTYLECITY_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapCityLabel;

struct SGMapStyleCityEntry {
    enum { EffectDiagonal = 1, EffectStraight = 2, EffectShadow = 3, EffectFont = 4 };
    enum { PanelFrame = 1 };

    unsigned m_from;
    unsigned m_to;
    SGMapStylePosition m_anchor;
    unsigned m_icon;
    unsigned m_font;
    unsigned m_color;
    unsigned m_outlineFont;
    int m_effect;
    CGNamePoint m_effectOffset;
    unsigned m_effectColor;
    unsigned m_panel : 8;
    unsigned m_hasGlyphHeight : 1;
    unsigned m_panelColor;
    CGNamePoint m_panelOffset;
    CGNamePoint m_panelMargin;
    int m_textPosition;
    CGNamePoint m_panelCorner;
    unsigned m_borderColor;
    unsigned m_borderWidth;
    unsigned m_shadowColor;
    int m_96;
};

class CGMapStyleCity : public CGMapStylePoint {
public:
    CGMapStyleCity(CGMapPointContext *context, unsigned short type, int isCapital);
    virtual ~CGMapStyleCity();
    virtual CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing, int isSmall);
    virtual int city14(int);
    virtual int iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isSelected) __asm__("FUN_09277728");
    virtual void releaseTexture(SGMapPointDrawing *drawing);
    unsigned layoutLabels(int kind, const unsigned *text, unsigned length, SGMapCityLabel *labels, unsigned char maximalCount)
        __asm__("FUN_09277998");
    void addText(CGMapStyleImageInitializer *initializer, const CGNamingText &text, const SGMapCityLabel *labels, unsigned char count)
        __asm__("FUN_092784c4");
    void drawLabels(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position, const int *text,
                    const SGMapCityLabel *labels, unsigned char count, int isSelected) __asm__("FUN_09277bbc");
    int iconHeight() __asm__("FUN_092775ac");
    void update(int isStyleChanged, int isForced) __asm__("FUN_0927791c");

private:
    void selectEntry(int isStyleChanged, int isForced, int isSelected, unsigned *count,
                     const SGMapStyleCityEntry **entries, const SGMapStyleCityEntry **entry) __asm__("FUN_092777a4");

    unsigned m_entryCount;
    const SGMapStyleCityEntry *m_entries;
    const SGMapStyleCityEntry *m_entry;
    CGMapStyleTexture m_texture;
    unsigned short m_textureUsers;
    unsigned m_selectedCount;
    const SGMapStyleCityEntry *m_selectedEntries;
    const SGMapStyleCityEntry *m_selectedEntry;
    const SGMapStyleLineLayer *m_textPositions;
    unsigned m_textPositionCount;
    unsigned short m_type;
    int m_isCapital;
};

#endif
