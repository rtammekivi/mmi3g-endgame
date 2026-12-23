#ifndef CGMAPSTYLESTREETSIGN_H
#define CGMAPSTYLESTREETSIGN_H

#pragma interface
#include "CGMapStylePoint.h"
#include "CGMapStyleOutline.h"

struct SGMapStyleShadow;
class CGNamingText;

struct SGMapSignShadow {
    CGNamePoint m_offset;
    unsigned m_color;
};

struct SGMapStyleSignIcon {
    unsigned m_icon;
    SGMapStylePosition m_textPosition;
    CScreenPoint m_textOrigin;
    CScreenSize m_textSize;
    int m_font;
    unsigned m_textColor;
    int m_36;
};

class CGMapStyleRoadSign : public CGMapStylePoint {
public:
    CGMapStyleRoadSign(CGMapPointContext *context, int type);
    virtual ~CGMapStyleRoadSign();
    int iconSize(const unsigned *text, SGMapStyleIconSize *size, SGMapStylePosition *textPosition)
        __asm__("FUN_0927b8dc");
    void addImages(CGMapStyleImageInitializer *initializer, const CGNamingText &text, unsigned char variant) __asm__("FUN_0927b2c0");
    void addImages(CGMapStyleImageInitializer *initializer, const CGNamingText *text, unsigned char variant) __asm__("FUN_0927b2c0");
    CGMapDrawTarget *draw(const unsigned *text, CGMapDrawContext *context, const CGNamePoint &position, unsigned char variant)
        __asm__("FUN_0927b4d4");

private:
    enum { IconCount = 5, NoIcon = 255, ShadowBit = 2, LayerSign = 2, MaximumLength = 15 };

    struct Entry {
        unsigned m_from;
        unsigned m_to;
        unsigned m_flags;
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
    const SGMapSignShadow **m_shadow;
};

#endif
