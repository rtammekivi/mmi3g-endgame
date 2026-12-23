#ifndef CGMAPSTYLEMANEUVER_H
#define CGMAPSTYLEMANEUVER_H

#pragma interface
#include "CGMapDrawContext.h"
#include "CGMapStylePoint.h"
#include "CHBList.h"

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

struct SGMapLineStyle {
    int m_width;
    int m_borderWidth;
    CGNameColor m_color;
    CGNameColor m_borderColor;
    int m_isEnabled;
    int m_20[3];
};

class CGMapLineRange {
public:
    ~CGMapLineRange();

private:
    char m_value[22];
};

class CGMapLineFlags {
public:
    ~CGMapLineFlags();

private:
    char m_value[2];
};

struct SGMapLineEnd {
    int m_id[2];
    CGMapLineRange m_range;
    CGMapLineFlags m_flags;
};

struct SGMapLineStyles {
    SGMapLineStyles();

    SGMapLineStyle m_lines[3];
    SGMapLineEnd m_ends[2];
    int m_160[2];
};

struct SGMapManeuverCircle {
    int m_x;
    int m_y;
    unsigned short m_8;
    unsigned short m_radius;
    int m_12[2];
};

class CGMapLineDevice {
public:
    virtual void device0();
    virtual void device1();
    virtual void device2();
    virtual void setLineStyle(int style, const SGMapLineStyles &styles);
    virtual void device4();
    virtual void device5();
    virtual void device6();
    virtual void device7();
    virtual void device8();
    virtual void device9();
    virtual void device10();
    virtual void device11();
    virtual void device12();
    virtual void device13();
    virtual void device14();
    virtual void device15();
    virtual void device16();
    virtual void device17();
    virtual void drawLine(const CHBList<CGNamePoint> &points, int style, int isClosed);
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
