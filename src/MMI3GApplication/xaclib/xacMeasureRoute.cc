/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CXacSegmentC1EPKcPKv=0x0828e320 */

struct CXacSegment {
    CXacSegment(const char *route, const void *position);

    const char *m_route;
    const void *m_position;
};

const void *xacRoutePosition(const char *route) __asm__("FUN_0828f8c0");
void xacMeasure(char *result, const char *route, const CXacSegment *segment) __asm__("FUN_082c453c");

void xacMeasureRoute(const char *guidance, char *result) __asm__("FUN_0828f9e0");

void xacMeasureRoute(const char *guidance, char *result)
{
    CXacSegment segment(guidance + 576, xacRoutePosition(guidance + 224));
    xacMeasure(result + 24, guidance + 4, &segment);
}
