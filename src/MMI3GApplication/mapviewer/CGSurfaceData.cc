/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGSurfaceEventC1EPv=0x093483e8 _ZTV14CGSurfaceEvent=0x09a13224 __movstrSI12_i4=0x0804d180 */
#include "CGSurfaceData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCheckTileLimit __asm__("d_09d8ab6c");
extern const CHBTraceInfo traceCancelRequests __asm__("d_09d8ab78");
extern const CHBTraceInfo traceRequestError __asm__("d_09d8ab54");
extern const char s_cancelling[] __asm__("s_09a12cb4");
extern const char s_requestFailed[] __asm__("s_09a12d8c");
extern const char s_CGSurfaceData_cpp[] __asm__("s_09a12b7c");
extern const char s_tileLimit[] __asm__("s_09a12b4c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

bool CGSurfaceData::checkTileLimit()
{
    CHBTrace trace(&traceCheckTileLimit);
    bool fits = m_tiles.count() < m_tileLimit;
    do {
        trace.info(s_tileLimit, m_tileLimit, m_tiles.count(), !fits);
    } while (0);
    return fits;
}

void CGSurfaceData::stopTimer()
{
    if (m_timer.isRunning())
        m_timer.stop();
}

void CGSurfaceData::cancelRequests(unsigned layer)
{
    CHBTrace trace(&traceCancelRequests);
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        if (layer == m_requests.at(i).m_layer) {
            const CGSurfaceRequest &request = m_requests.at(i);
            trace.info(s_cancelling, request.m_layer, m_requests.at(i).container());
            m_requests.remove(i, i);
        }
    }
}

void CGSurfaceData::processContainerRequestError(const CGSurfaceEvent *event)
{
    CHBTrace trace(&traceRequestError);
    CGSurfaceRequest request = event->request();
    m_errors.append(event);
    trace.info(s_requestFailed, request.m_layer, request.m_container);
    if (m_state != 1)
        hbAssertFailed(380, s_CGSurfaceData_cpp);
    requestNext();
}

int equalTiles(const CGSurfaceTile *a, const CGSurfaceTile *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int hasBoth = (a != 0) & (b != 0);
        if (hasBoth) {
            if (n >= 0) {
                equal = 1;
                while (n-- > 0 && equal) {
                    if (!(a[n] == b[n]))
                        equal = 0;
                }
            }
        }
    }
    return equal;
}
CGSurfaceEvent::CGSurfaceEvent(void *data) : m_state(0), m_request(0), m_data(data), m_flags(0)
{
}
