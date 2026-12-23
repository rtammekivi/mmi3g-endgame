#ifndef CGMAPSTYLEAREA_H
#define CGMAPSTYLEAREA_H

#pragma interface
#include "CGMapStylePoint.h"

class CGNameFont;
class CGMapAreaColor : public CGNameColor {
public:
    CGMapAreaColor();
};

struct CGMapAreaStyles {
    CGMapAreaStyles();

    CGNameColor m_color;
    int m_pattern;
    CGNameColor m_borderColor;
    int m_isFilled;
    int m_borderWidth;
    CGNameColor m_lineColor;
    int m_isEnabled;
    int m_hasBorder;
    int m_isRaised;
    int m_hasShadow;
};

class CGMapAreaDevice {
public:
    virtual void device0();
    virtual void device1();
    virtual void device2();
    virtual void device3();
    virtual void device4();
    virtual void device5();
    virtual int allocateAreaStyle(const CGMapAreaStyles &styles);
    virtual void setAreaStyle(int style, const CGMapAreaStyles &styles);
};

struct SGMapStyleAreaFill {
    enum { FlagPattern = 3 };
    int flag(int bit) const { return m_flags >> bit & 1; }

    unsigned m_color;
    unsigned m_borderColor;
    unsigned m_flags;
    int m_borderWidth;
    unsigned m_lineColor;
    int m_pattern;
};

struct SGMapStyleAreaEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleAreaFill m_fill;
};

struct SGMapStyleAreaName {
    enum { OutlineDiagonal = 1, OutlineStraight = 2, OutlineFont = 4 };

    unsigned m_font;
    unsigned m_outlineFont;
    unsigned m_color;
    unsigned m_outline;
    CGNamePoint m_outlineOffset;
    unsigned m_outlineColor;
};

struct SGMapStyleAreaNameEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleAreaName m_name;
};

class CGNameRect;

class CGMapStyleArea : public CGMapStyle {
public:
    CGMapStyleArea(CGMapPointContext *context, unsigned short type, int isHeight);
    virtual ~CGMapStyleArea();
    void load(int isStyleChanged, int scale, bool isForced, int mode) __asm__("FUN_0927da5c");
    int setNaming(int isEnabled) __asm__("FUN_0927dc04");
    void setPass(int pass) __asm__("FUN_0927dccc");
    void measure(const int *text, CGNameRect *bounds, int length) __asm__("FUN_0927d4bc");
    void draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position, const int *text, int length)
        __asm__("FUN_0927d564");

private:
    CGMapAreaDevice *areaDevice() { return (CGMapAreaDevice *)m_context->m_device; }
    void apply() __asm__("FUN_0927d974");
    void hide() __asm__("FUN_0927d940");

    int m_areaStyle;
    unsigned m_entryCount;
    const SGMapStyleAreaEntry *m_entries;
    const SGMapStyleAreaFill *m_fill;
    unsigned m_nameCount;
    const SGMapStyleAreaNameEntry *m_names;
    const SGMapStyleAreaName *m_name;
    int m_type;
    int m_isHeight;
};

#endif
