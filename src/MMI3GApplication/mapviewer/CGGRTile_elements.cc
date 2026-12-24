/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SGGRColorC1Ev=0x092cf2e8 _ZN10SGGRLimitsC1ERK12SGGRPositionS2_=0x08d0b784 */
#include "CGGRTile.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddLine __asm__("d_09d896dc");
extern const char textStyles[] __asm__("s_09a06d00");
extern const char textKind[] __asm__("s_09a06d30");
extern const char textAdded[] __asm__("s_09a06d50");
extern const CHBTraceInfo traceLoadElements __asm__("d_09d896f4");

enum { LineElement = 2, BuildingElement = 5, RouteRenderer = 4, LineVertexSize = 12, VertexSize = 6 };

void CGGRTile::addLine(int element, CGGRRouteMarker *marker, const SGGRTilePlacement *placement, unsigned char shift)
{
    CHBTrace trace(&traceAddLine);
    CGGRRouteMarker *routeMarker = m_context->routeMarker();
    SGGRElementAttribute attribute;
    unsigned short index = element;
    m_data->m_geometry->describe(index, &attribute);
    const SGGRDrawInfo *drawInfo = m_context->m_drawInfo;
    trace.info(textStyles, marker, drawInfo, m_styles);
    int isAdded = 0;
    int isActive = marker && drawInfo;
    if (isActive) {
        if (m_styles) {
            trace.info(textKind, attribute.m_kind == SGGRElementAttribute::IsTunnel, attribute.m_kind == SGGRElementAttribute::IsBridge,
                attribute.roadClass() <= m_styles->m_tunnels.m_largestClass);
            if ((attribute.m_kind == SGGRElementAttribute::IsTunnel || attribute.m_kind == SGGRElementAttribute::IsBridge)
                && attribute.roadClass() <= m_styles->m_tunnels.m_largestClass) {
                isAdded = routeMarker->addElement(m_styles, &m_data, element, drawInfo->view().scale());
                trace.info(textAdded, element, isAdded);
            }
        }
    }
    if (!isAdded && m_styles) {
        SGGRColor color;
        color.m_value = attribute.m_color;
        const CGGRLineStyle *style = m_styles->m_streets.style(&attribute);
        unsigned pointCount = attribute.m_pointCount;
        const void *vertices = m_nextLineVertex;
        m_data->m_geometry->points(index, 0, 1, this);
        SGGRElementBounds bounds;
        m_data->m_geometry->readBounds(index, &bounds);
        SGGRLimits limits(SGGRPosition((bounds.m_left - placement->m_x) >> shift, (bounds.m_top - placement->m_y) >> shift),
            SGGRPosition((bounds.m_right - placement->m_x) >> shift, (bounds.m_bottom - placement->m_y) >> shift));
        addLineStrip(vertices, pointCount, style, &limits, &color, attribute.m_priority);
    }
}

void CGGRTile::loadElements()
{
    CHBTrace trace(&traceLoadElements);
    int linePoints = 0;
    int buildingPoints = 0;
    if (m_styles) {
        CGGRTileJob *firstJob = m_changedJobs;
        CGGRTileJob *lastJob = m_lastChangedJob;
        m_lastChangedJob = 0;
        m_changedJobs = 0;
        int firstLine = m_data->m_geometry->firstElement(LineElement);
        int firstBuilding = m_data->m_geometry->firstElement(BuildingElement);
        int first = firstLine;
        if (first >= firstBuilding)
            first = firstBuilding;
        int lastLine = m_data->m_geometry->lastElement(LineElement);
        int lastBuilding = m_data->m_geometry->lastElement(BuildingElement);
        int last = lastLine;
        if (last <= lastBuilding)
            last = lastBuilding;
        for (int i = first; i <= last; i++) {
            switch (m_data->m_geometry->elementType(i)) {
            case LineElement:
                linePoints += (unsigned short)m_data->m_geometry->pointCount(i);
                break;
            case BuildingElement:
                buildingPoints += (unsigned short)m_data->m_geometry->pointCount(i);
                break;
            }
        }
        unsigned char shift;
        SGGRTilePlacement placement;
        m_data->m_geometry->readPlacement(&placement, &shift);
        if (linePoints)
            m_nextLineVertex = m_lineVertices = operator new(linePoints * LineVertexSize);
        if (buildingPoints)
            m_vertices = m_firstVertex = (SGGRVertex *)operator new(buildingPoints * VertexSize);
        CGGRRouteMarker *marker = m_context->activeRenderer() == m_context->renderer(RouteRenderer) ? m_context->routeMarker() : 0;
        for (int i = first; i <= last; i++) {
            switch (m_data->m_geometry->elementType(i)) {
            case LineElement:
                addLine(i, marker, &placement, shift);
                break;
            case BuildingElement:
                addBuilding(i);
                break;
            }
        }
        if (m_lastChangedJob)
            m_lastChangedJob->setNext(firstJob);
        else
            m_changedJobs = firstJob;
        if (lastJob)
            m_lastChangedJob = lastJob;
    }
}
