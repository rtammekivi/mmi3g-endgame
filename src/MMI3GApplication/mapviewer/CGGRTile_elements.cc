/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGGRTile.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLoadElements __asm__("d_09d896f4");

enum { LineElement = 2, BuildingElement = 5, RouteRenderer = 4, LineVertexSize = 12, VertexSize = 6 };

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
