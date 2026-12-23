#ifndef CGMAPSTYLESTREETSIGN_H
#define CGMAPSTYLESTREETSIGN_H

#pragma interface
#include "CGMapStylePoint.h"
#include "CGMapStyleOutline.h"

struct SGMapStyleShadow;

struct SGMapStyleSignIcon {
    unsigned m_icon;
    SGMapStylePosition m_textPosition;
    int m_12[2];
    int m_textWidth;
    int m_24;
    int m_font;
    int m_32[2];
};

class CGMapStyleRoadSign : public CGMapStylePoint {
public:
    CGMapStyleRoadSign(CGMapPointContext *context, int type);
    virtual ~CGMapStyleRoadSign();
    int iconSize(const unsigned *text, SGMapStyleIconSize *size, SGMapStylePosition *textPosition)
        __asm__("FUN_0927b8dc");

private:
    enum { IconCount = 5, NoIcon = 255 };

    struct Entry {
        unsigned m_from;
        unsigned m_to;
        int m_8;
        SGMapStyleSignIcon m_icons[IconCount];
    };

    void selectEntry() __asm__("FUN_0927b168");
    int iconForText(const unsigned *text) __asm__("FUN_0927b7ec");

    int m_type;
    const Entry *m_entries;
    const SGMapStyleSignIcon *m_icons;
    unsigned m_entryCount;
    unsigned m_scale;
    int m_colorScheme;
    int m_variant;
    const SGMapStyleShadow **m_shadow;
};

#endif
