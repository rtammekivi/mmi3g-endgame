/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGMapStyleRangeD1Ev=0x0926a294 _ZN15CGMapStyleColorD1Ev=0x0926a286 */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGMapStyleRange {
public:
    ~CGMapStyleRange();

    char m_value[22];
};

class CGMapStyleColor {
public:
    ~CGMapStyleColor();

    char m_value[2];
};

struct CGMapStyleEntry {
    int m_id[2];
    CGMapStyleRange m_range;
    CGMapStyleColor m_color;
};

class CGMapStyleGroup {
public:
    void construct() __asm__("FUN_09336a00");

    char m_head[96];
    CGMapStyleEntry m_entries[2];
};

extern CGMapStyleGroup defaultManeuverStyle __asm__("d_09d856dc");
extern const CHBTraceInfo traceCGMapStyleManeuverRequestTexture __asm__("d_09d856d0");
extern const char textCGMapStyleManeuverRequestTexture[] __asm__("s_099fc834");

void staticInitCGMapStyleManeuver(int initialize, int priority) __asm__("FUN_09273ea8");

void staticInitCGMapStyleManeuver(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        defaultManeuverStyle.construct();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleManeuverRequestTexture, textCGMapStyleManeuverRequestTexture);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleManeuverRequestTexture);
    if (int now = priority == 0xffff && initialize == 0)
        defaultManeuverStyle.~CGMapStyleGroup();
}
