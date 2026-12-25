/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI18SGMapNameIconEntryEixEi=0x0929c214 _ZNK7CHBListI18SGMapNameIconEntryEixEi=0x0929c840 */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameHit.h"
#include "CGMapNameIconContainer.h"

extern "C" float sqrtf(float value);

extern const char noText[] __asm__("d_09a00ad8");

class CGMapNameIds {
public:
    virtual void ids0();
    virtual void ids1();
    virtual void ids2();
    virtual void ids3();
    virtual void ids4();
    virtual void ids5();
    virtual void ids6();
    virtual void ids7();
    virtual void globalId(unsigned long long tile, unsigned short element, int *low, int *high);
};

template <> const SGMapNameIconEntry &CHBList<SGMapNameIconEntry>::operator[](int index) const;

int CGMapNameIconContainer::collectNames(CGMapObjectSelection *hits, const SGMapNamePoint &point, CGMapNameDrawContext *context, CGMapNameIds *const ids)
{
    int priority = 0;
    if (entries().count())
        priority = entries()[0].m_priority;
    CGMapNameHit hit(noText);
    hit.m_type = 6;
    hit.m_name = CHBString(noText);
    hit.m_id = priority;
    hit.m_element = 0;
    hit.m_tile = (unsigned)m_serial;
    hit.m_longitude = m_geoPosition.m_x;
    hit.m_latitude = m_geoPosition.m_y;
    int dx = m_position.m_x - point.m_x;
    int dy = m_position.m_y - point.m_y;
    hit.m_distance = (unsigned)sqrtf(dx * dx + dy * dy);
    screenRect(&hit.m_area, context);
    hits->add(hit);
    int i = 0;
    int high = 0;
    int low = 0;
    for (; i < entries().count(); i++) {
        ids->globalId(entries()[i].m_tile, entries()[i].m_element, &low, &high);
        hit.m_56 = high;
        hit.m_60 = low;
        hit.m_type = 7;
        hit.m_name = CHBString(noText);
        hit.m_id = entries()[i].m_priority;
        hit.m_element = entries()[i].m_element;
        hit.m_tile = entries()[i].m_tile;
        hit.m_longitude = entries()[i].m_position.m_x;
        hit.m_latitude = entries()[i].m_position.m_y;
        screenRect(&hit.m_area, context);
        hits->add(hit);
    }
    return 1;
}
