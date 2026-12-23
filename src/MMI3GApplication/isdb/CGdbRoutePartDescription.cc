/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec */
#include "CGdbRoutePartDescription.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceStartNode __asm__("d_098218c4");
extern const CGnTraceContext traceStartPosition __asm__("d_098218d0");
extern const CGnTraceContext traceEndNode __asm__("d_098218dc");
extern const CGnTraceContext traceEndPosition __asm__("d_098218e8");
extern const char s_nodeIndex0NodeIndexMNodeEnd[] __asm__("s_098216c8");
extern const char s_invalidNodeIndex[] __asm__("s_098216f4");
extern const char s_posXMX1PosXMX2[] __asm__("s_09821708");
extern const char s_invalidPosition[] __asm__("s_09821790");
extern const char s_posXMX1PosXMX22[] __asm__("s_098217d8");

int CGdbRoutePartDescription::clipStartPoint(int nodeIndex, int posX, int posY)
{
    if (m_bagElement) {
        GN_LIGHT_ASSERT(nodeIndex >= 0 && nodeIndex <= m_nodeEnd, &traceStartNode, GnError, 122, s_nodeIndex0NodeIndexMNodeEnd, (s_invalidNodeIndex));
        m_isStartClipped = 1;
        switch (m_direction) {
        case DirectionForward:
            m_nodeStart = nodeIndex;
            m_x1 = posX;
            m_y1 = posY;
            return 1;
        case DirectionBackward:
            m_nodeEnd = nodeIndex + 1;
            m_x2 = posX;
            m_y2 = posY;
            return 1;
        default:
            return 0;
        }
    }
    GN_LIGHT_ASSERT((posX >= m_x1 || posX >= m_x2) && (posX <= m_x1 || posX <= m_x2) &&
                        (posY >= m_y1 || posY >= m_y2) && (posY <= m_y1 || posY <= m_y2),
                    &traceStartPosition, GnError, 148, s_posXMX1PosXMX2, (s_invalidPosition));
    m_x1 = posX;
    m_y1 = posY;
    m_isStartClipped = 1;
    return 1;
}

int CGdbRoutePartDescription::clipEndPoint(int nodeIndex, int posX, int posY)
{
    if (m_bagElement) {
        GN_LIGHT_ASSERT(nodeIndex >= 0 && nodeIndex <= m_nodeEnd, &traceEndNode, GnError, 172, s_nodeIndex0NodeIndexMNodeEnd, (s_invalidNodeIndex));
        m_isEndClipped = 1;
        switch (m_direction) {
        case DirectionForward:
            m_nodeEnd = nodeIndex + 1;
            m_x2 = posX;
            m_y2 = posY;
            return 1;
        case DirectionBackward:
            m_nodeStart = nodeIndex;
            m_x1 = posX;
            m_y1 = posY;
            return 1;
        default:
            return 0;
        }
    }
    GN_LIGHT_ASSERT((posX >= m_x1 || posX >= m_x2) && (posX <= m_x1 || posX <= m_x2) &&
                        (posY >= m_y1 || posY >= m_y2) && (posY <= m_y1 || posY <= m_y2),
                    &traceEndPosition, GnError, 198, s_posXMX1PosXMX22, (s_invalidPosition));
    m_x2 = posX;
    m_y2 = posY;
    m_isEndClipped = 1;
    return 1;
}

void CGdbRoutePartDescription::clear()
{
    m_firstRawRouteIndex = 0xffff;
    m_numberOfRawRouteVectors = 0;
    m_bagElement = 0;
    m_tile = CGdbElementBagPointer();
    m_bag = CGdbElementBagPointer();
    m_nodeStart = 0;
    m_nodeEnd = -1;
    m_x1 = 0;
    m_y1 = 0;
    m_x2 = 0;
    m_y2 = 0;
    m_228 = 0;
    m_232 = 0;
    m_40 = 0;
    m_isStartClipped = 0;
    m_isEndClipped = 0;
    m_direction = 0;
    m_56 = 0;
    m_60 = 0;
    m_64 = -1;
    m_68 = -1;
    m_72 = 0;
}
