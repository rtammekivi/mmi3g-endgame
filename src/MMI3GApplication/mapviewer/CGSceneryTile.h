#ifndef CGSCENERYTILE_H
#define CGSCENERYTILE_H

#pragma interface

#include "CGSceneryGeometry.h"

template <> const CGSceneryMesh &CHBList<CGSceneryMesh>::operator[](int index) const;

struct CGSceneryMeshes : CHBList<CGSceneryMesh> {
    CGSceneryMeshes();
    ~CGSceneryMeshes();
    void removeAll() { resize(0, CGSceneryMesh()); }
};

template <> const CGSceneryBuffer &CHBList<CGSceneryBuffer>::operator[](int index) const;

struct CGSceneryBuffers : CHBList<CGSceneryBuffer> {
    CGSceneryBuffers();
    ~CGSceneryBuffers();
};

template <> const CGSceneryBuilding &CHBList<CGSceneryBuilding>::operator[](int index) const;

struct CGSceneryBuildings : CHBList<CGSceneryBuilding> {
    CGSceneryBuildings();
    ~CGSceneryBuildings();
};

struct CGSceneryFigure {
    CGSceneryObject m_object;
    int m_type;
};

struct CGSceneryFigures : CHBList<CGSceneryFigure> {
    CGSceneryFigures();
    ~CGSceneryFigures();
};

template <> const CGSceneryImage &CHBList<CGSceneryImage>::operator[](int index) const;

struct CGSceneryImages : CHBList<CGSceneryImage> {
    CGSceneryImages();
    ~CGSceneryImages();
};

struct CGSceneryTileId {
    CGSceneryTileId() : m_layer(0), m_tile(0) {}

    int m_layer;
    int m_tile;
};

struct CGSceneryPlace {
    CGSceneryPlace(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

class CGSceneryTerrain {
public:
    virtual ~CGSceneryTerrain();
    virtual void v2();
    virtual int findHeight(const CGSceneryPlace &place, float &height, CGSceneryNamingHint &hint);
};

class CGSceneryTile {
public:
    CGSceneryTile();
    virtual ~CGSceneryTile();

    void clear() __asm__("FUN_0936dc7c");
    void updateHeights(CGSceneryTerrain *terrain) const __asm__("FUN_0936be90");
    void moveBuildingMeshes() __asm__("FUN_0936c548");
    void setScale(const CGSceneryPoint &scale) __asm__("FUN_0936bc84");
    const CGSceneryBuildings &buildings() const { return m_buildings; }
    int hasSides() const { return m_hasSides; }
    const CGSceneryBuffers &buffers() const { return m_buffers; }
    const CGSceneryMeshes &meshes() const { return m_meshes; }
    const CGSceneryImages &images() const { return m_images; }
    const CGSceneryPoint &origin() const { return m_origin; }
    const CGSceneryBox &box() const { return m_box; }
    const float &height() const { return m_height; }
    const CGSceneryMesh &mesh(int array) const { return m_meshes[array]; }

protected:
    CGSceneryMeshes m_meshes;
    CGSceneryBuffers m_buffers;
    CGSceneryBuildings m_buildings;
    CGSceneryFigures m_figures;
    CGSceneryImages m_images;
    CGSceneryTileId m_id;
    CGSceneryPoint m_origin;
    CGSceneryPoint m_scaledOrigin;
    CGSceneryBox m_box;
    float m_radius;
    int m_isLoaded;
    mutable float m_height;
    mutable CGSceneryNamingHint m_hint;
    int m_hasSides;
};

#endif
