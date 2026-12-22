/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CGRGSElement {
    enum { ExitLeft = 129, ExitRight = 130, LastRoad = 11 };

    int isRoad() const 
    {
        if (m_symbol > LastRoad)
            return 0;
        return 1;
    }

    unsigned m_symbol;
    unsigned char m_direction;
    unsigned char m_attributes;
};

class CGRGSIntersection {
public:
    unsigned size() const __asm__("FUN_0833fac0");
    const CGRGSElement &at(unsigned index) const __asm__("FUN_0833fbf4");
    unsigned maneuver() const __asm__("FUN_080cf574");
};

class CGRGSParser {
public:
    void setIntersection(const CGRGSIntersection &intersection) __asm__("FUN_080cf610");
    int isStart(const CGRGSElement *element) const __asm__("FUN_080cf73c");

private:
    enum { ElementAmount = 30 };

    int m_0[48];
    unsigned short m_maneuver;
    CGRGSElement m_elements[ElementAmount];
    unsigned m_amount;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceSetIntersection __asm__("d_09a6c714");
extern const char s_maneuver[] __asm__("s_093e1f1c");
extern const char s_file[] __asm__("s_093e1f28");
extern const char s_element[] __asm__("s_093e1f38");

void CGRGSParser::setIntersection(const CGRGSIntersection &intersection)
{
    CHBTrace trace(&traceSetIntersection);
    unsigned amount = intersection.size();
    m_maneuver = intersection.maneuver();
    trace.info(s_maneuver, m_maneuver);
    if (amount > ElementAmount)
        hbAssertFailed(149, s_file);
    if (amount > ElementAmount)
        amount = ElementAmount;
    for (unsigned i = 0; i < amount; i++) {
        m_elements[i].m_symbol = intersection.at(i).m_symbol;
        m_elements[i].m_direction = intersection.at(i).m_direction;
        m_elements[i].m_attributes = intersection.at(i).m_attributes;
        trace.info(s_element, i, intersection.at(i).m_symbol, intersection.at(i).m_direction,
                   intersection.at(i).m_attributes);
    }
    m_amount = amount;
}

int CGRGSParser::isStart(const CGRGSElement *element) const
{
    if (!element)
        return 0;
    if ((element->m_attributes & 1) &&
        element->m_symbol != CGRGSElement::ExitLeft &&
        element->m_symbol != CGRGSElement::ExitRight)
        return 1;
    return element->isRoad();
}
