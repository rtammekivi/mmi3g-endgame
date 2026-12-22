/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CRGWidgetCollectorC1Ev=0x082bf634 */
#pragma interface
#include "rgTrace.h"

class CRGWidget {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void v16() = 0;
    virtual int kind() = 0;
};

class CRGWidgetCollector {
public:
    void add(CRGWidget *widget) __asm__("FUN_082bf53c");
    int contains(CRGWidget *widget) __asm__("FUN_082bf4a4");
    void append(CRGWidget *const *widget) __asm__("FUN_082bf3bc");
};

struct SWidgetSlots {
    SWidgetSlots &operator=(const SWidgetSlots &other) __asm__("FUN_082bf3e4");

    int m_0;
    int m_slots[20];
};

extern const char s_invalidWidget[] __asm__("s_094670d0");
extern const char s_registerFailed[] __asm__("s_09467104");

const char *widgetName(int kind) __asm__("FUN_0829c3c0");

void CRGWidgetCollector::add(CRGWidget *widget)
{
    if (!widget)
        rgTrace(&traceInfo, s_invalidWidget);
    else if (!contains(widget))
        append(&widget);
    else
        rgTrace(&traceInfo, s_registerFailed, widgetName(widget->kind()));
}

SWidgetSlots &SWidgetSlots::operator=(const SWidgetSlots &other)
{
    if (this != &other) {
        for (unsigned int i = 0; i <= 19; i++)
            m_slots[i] = other.m_slots[i];
    }
    return *this;
}
