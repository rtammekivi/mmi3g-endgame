/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGfPointListC1Ev=0x083c1cd0 _ZN12CGfPointListD1Ev=0x083c1cf4 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_file[] __asm__("s_094f2d90");
extern const char s_calculateArc[] __asm__("s_094f3950");

extern const CHBTraceInfo traceArc __asm__("d_09cd9b1c");

void *allocateMemory(unsigned size) __asm__("FUN_0805e5e0");

class CGfPointList {
public:
    CGfPointList();
    ~CGfPointList();
    int count() const { return m_count; }
    gf_point_t &operator[](int index) __asm__("FUN_083c3518");
    void append(const CBrowserPoint &point) __asm__("FUN_083c36e4");

private:
    int m_count;
    int m_capacity;
    void *m_data;
    gf_point_t m_default;
};

void CHBEZPlusWave::calculateArc(const CBrowserRect *rect, int start, int sweep, gf_point_t **points, int *count)
{
    CHBTrace trace(&traceArc);
    trace.info(s_calculateArc);
    if ((!points && (hbAssertFailed(1352, s_file), 1)) || (!rect && (hbAssertFailed(1352, s_file), 1)) ||
        (!count && (hbAssertFailed(1352, s_file), 1)))
        return;
    CGfPointList list;
    int x = rect->width / 2;
    int y = rect->height / 2;
    list.append(CBrowserPoint(rect->x + x, rect->y + y));
    while (false) {
    }
    *count = list.count();
    *points = (gf_point_t *)allocateMemory(*count * sizeof(gf_point_t));
    for (int i = 0; i < *count; i++) {
        list[i].x += m_barWidth;
        (*points)[i] = list[i];
    }
}
