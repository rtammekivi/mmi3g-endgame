/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SGGRBoundsC1Ev=0x092b20d0 _ZN12SGGRTileRectC1ERK12SGGRPositionRK12SGGRTileSize=0x080bc2a0 */
#include "CGGRTileRenderer.h"
#include "CGGRDrawContext.h"

float ceil(float value) __asm__("FUN_0804c594");

extern const CHBTraceInfo traceDrawOverlay __asm__("d_09d890c4");

struct SGGRTileSize {
    SGGRTileSize(int width, int height) : m_width(width), m_height(height) {}

    int m_width;
    int m_height;
};

struct SGGRTileRect {
    SGGRTileRect(const SGGRPosition &position, const SGGRTileSize &size);

    SGGRPosition m_position;
    SGGRTileSize m_size;
};

class CGGRTileOverlay {
public:
    enum { CornerCount = 4 };

    const SGGRPoint &corner(int index) const { return m_corners[index]; }

private:
    SGGRPoint m_corners[CornerCount];
};

class CGGRTileSource {
public:
    virtual void unused0();
    virtual void collect(const SGGRTileRect &area, int isMarked, CGGRTileJobList *jobs);
};

struct SGGRDrawTarget {
    int m_0[2];
    CGGRMutex m_mutex;
};

void CGGRTileRenderer::drawOverlay(CGGRDrawContext *context, CGGRTileSource *source, CGGRTileOverlay *overlay, unsigned char isMarked,
                                   CGGRTileJobList *jobs)
{
    CHBTrace trace(&traceDrawOverlay);
    int isInvalid = !source || !overlay;
    if (isInvalid)
        return;
    SGGRBounds bounds;
    for (int i = CGGRTileOverlay::CornerCount; i--;)
        bounds.include(SGGRPoint(overlay->corner(i).x() * 1250.0 / 9.0, overlay->corner(i).y() * 90.0));
    SGGRPosition from((int)bounds.m_from.x(), (int)bounds.m_from.y());
    SGGRPosition to((int)ceil(bounds.m_to.x()), (int)ceil(bounds.m_to.y()));
    SGGRTileRect area(from, SGGRTileSize(to.m_x - from.m_x, to.m_y - from.m_y));
    SGGRDrawTarget *&target = *(SGGRDrawTarget **)context;
    target->m_mutex.lock();
    source->collect(area, isMarked, jobs);
    target->m_mutex.unlock();
}
