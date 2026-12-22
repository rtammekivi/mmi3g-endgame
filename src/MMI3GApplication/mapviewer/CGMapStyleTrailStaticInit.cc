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

extern CGMapStyleGroup defaultTrailStyle __asm__("d_09d855a4");
extern const CHBTraceInfo traceCGMapStyleTrailDrawTemp __asm__("d_09d85658");
extern const char textCGMapStyleTrailDrawTemp[] __asm__("s_099fc2a4");
extern const CHBTraceInfo traceCGMapStyleTrailToRelativeCG3DVector2D __asm__("d_09d8564c");
extern const char textCGMapStyleTrailToRelativeCG3DVector2D[] __asm__("s_099fc2d8");

void staticInitCGMapStyleTrail(int initialize, int priority) __asm__("FUN_09271ab4");

void staticInitCGMapStyleTrail(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleTrailDrawTemp, textCGMapStyleTrailDrawTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleTrailToRelativeCG3DVector2D, textCGMapStyleTrailToRelativeCG3DVector2D);
    if (int now = priority == 0xffff && initialize == 1)
        defaultTrailStyle.construct();
    if (int now = priority == 0xffff && initialize == 0)
        defaultTrailStyle.~CGMapStyleGroup();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleTrailToRelativeCG3DVector2D);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleTrailDrawTemp);
}
