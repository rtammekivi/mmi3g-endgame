/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameHit.h"
#include "CGMapNameIcon.h"

extern "C" float sqrtf(float value);

extern const char noText[] __asm__("d_09a00ca4");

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

int CGMapNameIcon::collectNames(CGMapObjectSelection *const hits, const SGMapNamePoint &point, CGMapNameDrawContext *const context, CGMapNameIds *const ids)
{
    
    CGMapNameHit hit(noText);
    hit.m_type = 0;
    hit.m_name = CHBString(noText);
    hit.m_id = shownPriority();
    hit.m_element = m_element;
    hit.m_tile = m_tile;
    hit.m_longitude = m_geoPosition.m_x;
    hit.m_latitude = m_geoPosition.m_y;
    int high = 0;
    int low = 0;
    ids->globalId(m_tile, m_element, &low, &high);
    if (!high && !low) {
        high = m_globalHigh;
        low = m_globalLow;
    }
    hit.m_56 = high;
    hit.m_60 = low;
    int dx = m_position.m_x - point.m_x;
    int dy = m_position.m_y - point.m_y;
    hit.m_distance = (unsigned)sqrtf(dx * dx + dy * dy);
    screenRect(&hit.m_area, context);
    hits->add(hit);
    return 1;
}
