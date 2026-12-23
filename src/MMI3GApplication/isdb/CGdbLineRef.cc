/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbLineRef.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetElementIndex __asm__("d_0981faac");
extern const CGnTraceContext traceGetFirstPoint __asm__("d_0981fab8");
extern const CGnTraceContext traceGetLastPoint __asm__("d_0981fac4");
extern const char s_isGdbLineReference[] __asm__("s_0981f280");
extern const char s_thisIsNotAGdbLine[] __asm__("s_0981f298");

unsigned short CGdbLineRef::getElementIndex() const
{
    GN_LIGHT_ASSERT(isGdbLineReference(), &traceGetElementIndex, GnError, 164, s_isGdbLineReference, (s_thisIsNotAGdbLine));
    return m_elementIndex;
}

short CGdbLineRef::getFirstPoint() const
{
    GN_LIGHT_ASSERT(isGdbLineReference(), &traceGetFirstPoint, GnError, 171, s_isGdbLineReference, (s_thisIsNotAGdbLine));
    return m_firstPoint;
}

short CGdbLineRef::getLastPoint() const
{
    GN_LIGHT_ASSERT(isGdbLineReference(), &traceGetLastPoint, GnError, 177, s_isGdbLineReference, (s_thisIsNotAGdbLine));
    return m_lastPoint;
}

int CGdbLineRef::containsRawPos(int rawPos) const
{
    int isContained = 0;
    if (m_rawRoutePos <= rawPos && rawPos < m_rawRoutePos + (unsigned short)m_rawRouteCount)
        isContained = 1;
    return isContained;
}
