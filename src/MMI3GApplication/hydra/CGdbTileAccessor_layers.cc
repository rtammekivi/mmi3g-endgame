/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CGdbTileAccessor.h"

extern const CGnTraceContext traceNumberOfLayerElements __asm__("d_099f3b94");
extern const CGnTraceContext traceFirstLayerElement __asm__("d_099f3ba0");
extern const CGnTraceContext traceLayerIndex __asm__("d_099f3bac");
extern const CGnTraceContext traceFirstDrawnElement __asm__("d_099f3bb8");
extern const CGnTraceContext traceLastDrawnElement __asm__("d_099f3bc4");
extern const char s_false[] __asm__("s_099f351c");
extern const char s_isFalse[] __asm__("s_099f35e0");
extern const char s_notImplemented[] __asm__("s_099f3524");

unsigned CGdbTileAccessor::readNumberOfLayerElements(int layer) const
{
    switch (layer) {
    case TileAreas:
        return m_elements->m_numberOfAreas;
    case TileWays:
        return m_elements->m_numberOfWays;
    case TileRoads:
    case TileBridges:
        return m_elements->m_numberOfPoints;
    default:
        GN_LIGHT_ASSERT(false, &traceNumberOfLayerElements, GnWarning, 76, s_false, (s_notImplemented));
        return 0;
    }
}

unsigned CGdbTileAccessor::readFirstLayerElement(int layer) const
{
    switch (layer) {
    case TileAreas:
        return m_elements->hasAreas() ? m_elements->m_firstArea : 0;
    case TileWays:
        return m_elements->hasWays() ? m_elements->m_firstWay : 0;
    case TileRoads:
    case TileBridges:
        return m_elements->hasPoints() ? m_elements->m_firstPoint : 0;
    default:
        GN_LIGHT_ASSERT(false, &traceFirstLayerElement, GnWarning, 103, s_false, (s_notImplemented));
        return 0;
    }
}

int CGdbTileAccessor::readLayerIndex(int layer) const
{
    switch (layer) {
    case TileAreas:
        return m_elements->hasAreas() ? m_elements->m_areaIndex : -1;
    case TileWays:
        return m_elements->hasWays() ? m_elements->m_wayIndex : -1;
    case TileRoads:
    case TileBridges:
        return m_elements->hasPoints() ? m_elements->m_pointIndex : -1;
    default:
        GN_LIGHT_ASSERT(false, &traceLayerIndex, GnWarning, 127, s_false, (s_notImplemented));
        return -1;
    }
}

unsigned CGdbTileAccessor::readFirstDrawnElement(int layer) const
{
    switch (layer) {
    case TileAreas:
    case TileElements:
        return m_elements->m_firstWay;
    case TileRoads:
        return m_elements->m_firstRoad;
    case TileBridges:
        return m_elements->m_firstBridge;
    default:
        GN_LIGHT_ASSERT(false, &traceFirstDrawnElement, GnWarning, 155, s_isFalse, (s_notImplemented));
        return 0;
    }
}

int CGdbTileAccessor::readLastDrawnElement(int layer) const
{
    switch (layer) {
    case TileAreas:
    case TileElements:
        return m_elements->m_wayIndex;
    case TileRoads:
        return m_elements->m_firstRoad + m_elements->m_numberOfRoads - 1;
    case TileBridges:
        return m_elements->m_firstBridge + m_elements->m_numberOfBridges - 1;
    default:
        GN_LIGHT_ASSERT(false, &traceLastDrawnElement, GnWarning, 180, s_isFalse, (s_notImplemented));
        return -1;
    }
}
