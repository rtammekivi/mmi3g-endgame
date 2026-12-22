#ifndef CGLAYERINFO_H
#define CGLAYERINFO_H

#pragma interface

#include "CHBList.h"
#include "CHBStringList.h"

struct CGBoundingBox {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGTileLayer {
    int m_0;
    CGBoundingBox m_bounding;
    unsigned m_minimumScale;
    unsigned m_maximumScale;
    int m_1c;
    CHBStringList m_20;
    CHBStringList m_30;
    CHBStringList m_40;
    CHBStringList m_50;
};

struct CGRouteKey {
    unsigned m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_c;
};

struct CGRouteTileLayer : CGTileLayer {
    int m_routeType;
    CGRouteKey m_routeKey;
    unsigned char m_routeIndex;
    int m_78;
    long long m_stamp;
};

struct CGSceneryLayer {
    CGBoundingBox m_bounding;
    unsigned m_lods;
};

struct CGImageLayer {
};

struct CGSoarTerrainLayer {
    CGBoundingBox m_bounding;
    int m_10[2];
    int m_18[2];
    unsigned short m_depth;
    int m_24[3];
};

struct CGSurfaceArea {
    CGSurfaceArea() {}

    CGBoundingBox m_bounding;
    unsigned char m_level;
};

struct CGSurfaceLayer : CGSurfaceArea {
};

struct CGLayerInfo {
    enum { Tile = 0, RouteTile = 1, Scenery = 2, Image = 3, Surface = 4, SoarTerrain = 5 };

    unsigned m_type;
    unsigned m_handle;
    CGTileLayer m_tile;
    CGRouteTileLayer m_routeTile;
    CGSceneryLayer m_scenery;
    CGImageLayer m_image;
    CGSoarTerrainLayer m_soarTerrain;
    CGSurfaceLayer m_surface;
};

#endif
