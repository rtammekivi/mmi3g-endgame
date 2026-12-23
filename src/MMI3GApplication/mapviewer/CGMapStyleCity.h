#ifndef CGMAPSTYLECITY_H
#define CGMAPSTYLECITY_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapCityLabel;

struct SGMapStyleCityEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStylePosition m_anchor;
    unsigned m_icon;
    unsigned m_font;
    unsigned m_color;
    unsigned m_outlineFont;
    int m_effect;
    int m_effectWidth;
    int m_effectHeight;
    unsigned m_effectColor;
    unsigned m_background;
    unsigned m_backgroundColor;
    int m_56[4];
    int m_textPosition;
    int m_76[6];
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
