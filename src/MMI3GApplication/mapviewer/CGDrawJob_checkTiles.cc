/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 sqrt=0x08048dcc __floatdidf=0x08048fa8 _ZN10CGDrawAreaC1ERK11CGDrawPointS2_=0x080bc2a0 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCheckTiles __asm__("d_09d8a94c");
extern const CHBTraceInfo traceCalcRotationSquare __asm__("d_09d8a88c");
extern const char s_loadScale[] __asm__("s_09a10260");
extern const char s_tileReady[] __asm__("s_09a10280");
extern const char s_tileNotReady[] __asm__("s_09a10294");
extern const char s_rotationBox[] __asm__("s_09a1022c");

double squareRoot(double value) __asm__("FUN_08048dcc");

int CGDrawJob::checkTilesReadyToRender(CGDrawRequestList &ready, CGDrawRequestList &pending,
                                       CGDrawRequest *const *requests, int count) const
{
    CHBTrace trace(&traceCheckTiles);
    trace.info(s_loadScale, m_owner->m_loadScale);
    int isReady = 0;
    if (!requests) {
        hbAssertFailed(717, drawJobFile);
    } else {
        for (int i = count - 1; i >= 0; i--) {
            if (!requests[i]) {
                hbAssertFailed(721, drawJobFile);
                continue;
            }
            if (!requests[i]->isFixed() &&
                (!requests[i]->m_content.isValid() || requests[i]->m_content->m_source->info().m_isPending)) {
                ready.append(requests[i]);
            } else if (requests[i]->isReady(m_owner->m_loadScale)) {
                trace.info(s_tileReady, requests[i]->m_content->id(), requests[i]->m_content->m_segment);
                isReady = 1;
                ready.append(requests[i]);
            } else {
                trace.info(s_tileNotReady, requests[i]->m_content->id(), requests[i]->m_content->m_segment);
                pending.append(requests[i]);
            }
        }
    }
    return isReady || pending.count() == 0;
}

CGDrawArea CGDrawJob::calcRotationSquare() const
{
    CHBTrace trace(&traceCalcRotationSquare);
    const CGDrawCornerList &corners = m_owner->m_corners;
    CGDrawVector position = m_owner->m_view.m_position;
    CGDrawPoint center((int)position.m_x, (int)position.m_y);
    long long maximum = 0;
    for (int i = corners.count() - 1; i != -1; i--) {
        CGDrawPoint corner = corners.at(i).m_position;
        long long x = corner.m_x - center.m_x;
        long long y = corner.m_y - center.m_y;
        long long distance = x * x + y * y;
        if (maximum < distance)
            maximum = distance;
    }
    int radius = (int)squareRoot(maximum) + 1;
    center.subtract(CGDrawPoint(radius, radius));
    radius *= 2;
    int right = center.m_x + radius;
    int bottom = center.m_y + radius;
    trace.info(s_rotationBox, center.m_x, center.m_y, right, bottom);
    return CGDrawArea(center, CGDrawPoint(radius, radius));
}
