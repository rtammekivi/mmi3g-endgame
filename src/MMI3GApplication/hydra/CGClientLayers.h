#ifndef CGCLIENTLAYERS_H
#define CGCLIENTLAYERS_H

#pragma interface

#include "CGLayerInfo.h"
#include "CGnTrace.h"

struct CGClientPoint {
    CGClientPoint() : m_x(0), m_y(0) {}

    int m_x;
    int m_y;
};

struct CGClientBounds {
    CGClientPoint m_from;
    CGClientPoint m_to;
};

struct CGSceneryPoint {
    void clear()
    {
        m_x = 0;
        m_y = 0;
    }

    int m_x;
    int m_y;
};

struct CGSceneryBounds {
    void clear()
    {
        m_from.clear();
        m_to.clear();
    }

    CGSceneryPoint m_from;
    CGSceneryPoint m_to;
};

struct CGClientRouteKey {
    CGClientRouteKey() : m_index(0xee)
    {
        m_0 = 0;
        m_4 = 0;
        m_8 = 0;
        m_c = 0;
    }
    void set(unsigned a, unsigned b, unsigned c, unsigned d)
    {
        m_0 = a;
        m_4 = b;
        m_8 = c;
        m_c = d;
    }

    unsigned m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_c;
    unsigned char m_index;
};

struct SGLayer {
    unsigned m_type;
    unsigned m_handle;
    int m_tileType;
    CGBoundingBox m_tileBounding;
    unsigned m_tileMinimumScale;
    unsigned m_tileMaximumScale;
    int m_36;
    CHBStringList m_40;
    CHBStringList m_56;
    CHBStringList m_72;
    CHBStringList m_88;
    CGTileLayer m_routeTile;
    int m_routeType;
    unsigned m_routeKeyA;
    unsigned m_routeKeyB;
    unsigned m_routeKeyC;
    unsigned m_routeKeyD;
    unsigned char m_routeIndex;
    int m_224;
    long long m_stamp;
    CGBoundingBox m_sceneryBounding;
    unsigned m_lods;
    int m_256;
    CGBoundingBox m_soarBounding;
    int m_soarOriginX;
    int m_soarOriginY;
    double m_284;
    unsigned short m_depth;
    int m_296;
    int m_300;
    int m_soarValid;
    CGBoundingBox m_surfaceBounding;
    unsigned char m_level;
};

class CGClientLayer {
public:
    CGClientLayer();
    virtual ~CGClientLayer();
    virtual void destroy();

    unsigned m_handle;
};

class CGClientTileLayer : public CGClientLayer {
public:
    CGClientTileLayer();
    virtual ~CGClientTileLayer();
    static bool create(const SGLayer &info, CGClientTileLayer *&layer) __asm__("FUN_08c86aa4");

    int m_tileType;
    CGBoundingBox m_bounding;
    unsigned m_minimumScale;
    unsigned m_maximumScale;
    int m_36;
    CHBStringList m_40;
    CHBStringList m_56;
    CHBStringList m_72;
    CHBStringList m_88;
};

class CGClientRouteTileLayer : public CGClientTileLayer {
public:
    CGClientRouteTileLayer();
    static bool create(const SGLayer &info, CGClientRouteTileLayer *&layer) __asm__("FUN_08c870d8");

    int m_routeType;
    CGClientRouteKey m_routeKey;
    int m_128;
    long long m_stamp;
};

class CGClientSurfaceLayer : public CGClientLayer {
public:
    CGClientSurfaceLayer();
    static bool create(const SGLayer &info, CGClientSurfaceLayer *&layer) __asm__("FUN_08c86c44");
    CGClientBounds bounding() const __asm__("FUN_08c86bf0");

    unsigned char m_level;
    CGClientBounds m_bounding;
};

class CGClientSoarTerrainLayer : public CGClientLayer {
public:
    CGClientSoarTerrainLayer();
    virtual ~CGClientSoarTerrainLayer();
    static bool create(const SGLayer &info, CGClientSoarTerrainLayer *&layer) __asm__("FUN_08c86da4");

    int m_valid;
    CGClientBounds m_bounding;
    CGClientPoint m_28;
    double m_36;
    unsigned short m_depth;
    int m_48;
    int m_52;
};

class CGClientSceneryLayer : public CGClientLayer {
public:
    CGClientSceneryLayer();
    static bool create(const SGLayer &info, CGClientSceneryLayer *&layer) __asm__("FUN_08c86f58");

    CGSceneryBounds m_bounding;
    unsigned m_lods;
};

class CGClientImageLayer : public CGClientLayer {
public:
    CGClientImageLayer();
    virtual ~CGClientImageLayer();
    static bool create(const SGLayer &info, CGClientImageLayer *&layer) __asm__("FUN_08c87324");
};

#endif
