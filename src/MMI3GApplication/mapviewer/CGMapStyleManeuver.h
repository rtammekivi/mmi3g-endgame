#ifndef CGMAPSTYLEMANEUVER_H
#define CGMAPSTYLEMANEUVER_H

#pragma interface
#include "CGMapLineStyles.h"
#include "CGMapStylePoint.h"

struct SGMapStyleManeuverIcon {
    unsigned m_key;
    CGNamePoint m_anchor;
};

struct SGMapStyleManeuverLine {
    int m_width;
    int m_borderWidth;
    unsigned m_color;
    unsigned m_borderColor;
    int m_16[2];
};

struct SGMapStyleManeuverEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleManeuverIcon m_icon;
    SGMapStyleManeuverLine m_arrow;
    SGMapStyleManeuverLine m_line;
    SGMapStyleManeuverLine m_circle;
};

struct SGMapManeuverCircle {
    int m_x;
    int m_y;
    unsigned short m_8;
    unsigned short m_radius;
    int m_12[2];
};

class CGMapStyleManeuver : public CGMapStyle {
public:
    CGMapStyleManeuver(CGMapPointContext *context);
    virtual ~CGMapStyleManeuver();
    CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing) __asm__("FUN_092737cc");
    void releaseTexture(SGMapPointDrawing *drawing) __asm__("FUN_09273900");

    void draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position)
        __asm__("FUN_092739a8");
    void update(int isStyleChanged) __asm__("FUN_09273ab8");
    void update(int isStyleChanged, int isScaleChanged) __asm__("FUN_09273ab8");
    void drawCircles(const CHBList<SGMapManeuverCircle> &circles, const CGNamePoint &origin, float scale)
        __asm__("FUN_09273ca4");

private:
    CGMapLineDevice *lineDevice() { return (CGMapLineDevice *)m_context->m_device; }

    int m_lineStyle;
    unsigned m_entryCount;
    const SGMapStyleManeuverEntry *m_entries;
    const SGMapStyleManeuverEntry *m_entry;
    const SGMapStyleManeuverIcon *m_icon;
    CGMapStyleTexture m_texture;
    unsigned short m_textureUsers;
    int m_isLineShown;
};

#endif
