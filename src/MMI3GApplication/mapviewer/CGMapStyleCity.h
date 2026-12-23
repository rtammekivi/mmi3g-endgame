#ifndef CGMAPSTYLECITY_H
#define CGMAPSTYLECITY_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleCityEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStylePosition m_anchor;
    unsigned m_icon;
    int m_20[13];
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
