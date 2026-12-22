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

extern CGMapStyleGroup defaultRouteStyle __asm__("d_09d857cc");
extern const CHBTraceInfo traceCGMapStyleRouteDrawForTempTile __asm__("d_09d8588c");
extern const char textCGMapStyleRouteDrawForTempTile[] __asm__("s_099fd47c");
extern const CHBTraceInfo traceCGMapStyleRouteToRelativeCG3DVector2D __asm__("d_09d85880");
extern const char textCGMapStyleRouteToRelativeCG3DVector2D[] __asm__("s_099fd4b8");
extern const CHBTraceInfo traceCGMapStyleRouteDrawTemp __asm__("d_09d85874");
extern const char textCGMapStyleRouteDrawTemp[] __asm__("s_099fd4fc");

void staticInitCGMapStyleRoute(int initialize, int priority) __asm__("FUN_0927cb48");

void staticInitCGMapStyleRoute(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleRouteDrawForTempTile, textCGMapStyleRouteDrawForTempTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleRouteToRelativeCG3DVector2D, textCGMapStyleRouteToRelativeCG3DVector2D);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMapStyleRouteDrawTemp, textCGMapStyleRouteDrawTemp);
    if (int now = priority == 0xffff && initialize == 1)
        defaultRouteStyle.construct();
    if (int now = priority == 0xffff && initialize == 0)
        defaultRouteStyle.~CGMapStyleGroup();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleRouteDrawTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleRouteToRelativeCG3DVector2D);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMapStyleRouteDrawForTempTile);
}
