/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGMeshPosition {
public:
    CGMeshPosition(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

class CGMeshIndex {
public:
    void construct(const CGMeshPosition &position, int index) __asm__("FUN_09352406");
};

extern CGMeshIndex invalidMeshIndex __asm__("d_09d8ada0");
extern const CHBTraceInfo traceCGRegularMeshTriangulate __asm__("d_09d8adc4");
extern const char textCGRegularMeshTriangulate[] __asm__("s_09a1470c");
extern const CHBTraceInfo traceCGRegularMeshTriangulateEdgeFlip __asm__("d_09d8adb8");
extern const char textCGRegularMeshTriangulateEdgeFlip[] __asm__("s_09a14740");
extern const CHBTraceInfo traceCGRegularMeshDumpCellContent __asm__("d_09d8adac");
extern const char textCGRegularMeshDumpCellContent[] __asm__("s_09a1477c");

void staticInitCGRegularMesh(int initialize, int priority) __asm__("FUN_09353744");

void staticInitCGRegularMesh(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        invalidMeshIndex.construct(CGMeshPosition(-1, -1), -1);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGRegularMeshTriangulate, textCGRegularMeshTriangulate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGRegularMeshTriangulateEdgeFlip, textCGRegularMeshTriangulateEdgeFlip);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGRegularMeshDumpCellContent, textCGRegularMeshDumpCellContent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGRegularMeshDumpCellContent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGRegularMeshTriangulateEdgeFlip);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGRegularMeshTriangulate);
}
