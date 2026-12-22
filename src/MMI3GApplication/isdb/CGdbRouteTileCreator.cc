/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN20CGdbRouteTileCreatorC1Ev=0x08cb7788 _ZN6CMutexC1EPKc=0x080b63fc _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CGdbRouteTileCreator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceAddPoint __asm__("d_098215b0");
extern const CGnTraceContext traceAddLine __asm__("d_098215bc");
extern const char s_routeTileCreator[] __asm__("s_098210ec");
extern const char s_newBuffer[] __asm__("s_09821124");
extern const char s_insufficientFreeMemory[] __asm__("s_09821130");

CGdbRouteTileCreator::CGdbRouteTileCreator()
    : m_mutex(s_routeTileCreator), m_lines(0), m_lineCapacity(0), m_lineAmount(0), m_points(0), m_pointCapacity(0),
      m_pointAmount(0), m_hasExtraVectorAtStart(0), m_firstRawRouteIndex(0), m_lastRawRouteIndex(0)
{
    m_extraLine.m_extraPoints = 0;
}

void CGdbRouteTileCreator::clear()
{
    m_lineAmount = 0;
    m_pointAmount = 0;
    m_hasExtraVectorAtStart = 0;
    m_firstRawRouteIndex = 0;
    m_lastRawRouteIndex = 0;
}

unsigned CGdbRouteTileCreator::addPoint(int x, int y, int isReusable)
{
    CGnTraceScope trace(&traceAddPoint);
    if (isReusable && m_pointAmount > 1 && m_points && m_points[m_pointAmount - 2] == x &&
        m_points[m_pointAmount - 1] == y)
        return (m_pointAmount - 2) >> 1;
    while (m_pointAmount + 2 > m_pointCapacity || !m_points) {
        unsigned newSize = m_pointAmount * 2 + 2;
        if (newSize < MinimumBufferSize)
            newSize = MinimumBufferSize;
        int *newBuffer = new int[newSize];
        if (!newBuffer)
            GN_ASSERT(&traceAddPoint, GnError, 399, s_newBuffer, (s_insufficientFreeMemory));
        if (!newBuffer)
            return 0;
        if (m_points) {
            for (unsigned index = 0; (index < m_pointAmount) & (index < newSize); index++)
                newBuffer[index] = m_points[index];
            delete[] m_points;
        }
        m_points = newBuffer;
        m_pointCapacity = newSize;
    }
    unsigned index = m_pointAmount;
    m_pointAmount += 2;
    m_points[index] = x;
    m_points[index + 1] = y;
    return index >> 1;
}

unsigned CGdbRouteTileCreator::addLine(const TGdbRouteTileLine &line)
{
    CGnTraceScope trace(&traceAddLine);
    while (m_lineAmount >= m_lineCapacity || !m_lines) {
        unsigned newSize = m_lineAmount * 2 + 2;
        if (newSize < MinimumBufferSize)
            newSize = MinimumBufferSize;
        TGdbRouteTileLine *newBuffer = new TGdbRouteTileLine[newSize];
        if (!newBuffer)
            GN_ASSERT(&traceAddLine, GnError, 356, s_newBuffer, (s_insufficientFreeMemory));
        if (!newBuffer)
            return 0;
        if (m_lines) {
            for (unsigned index = 0; (index < m_lineAmount) & (index < newSize); index++)
                newBuffer[index] = m_lines[index];
            delete[] m_lines;
        }
        m_lines = newBuffer;
        m_lineCapacity = newSize;
    }
    unsigned index = m_lineAmount;
    m_lineAmount = index + 1;
    m_lines[index] = line;
    return index;
}
