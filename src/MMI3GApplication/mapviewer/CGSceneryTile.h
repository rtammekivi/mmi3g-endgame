#ifndef CGSCENERYTILE_H
#define CGSCENERYTILE_H

#pragma interface

#include "CGSceneryGeometry.h"

template <> const CGSceneryMesh &CHBList<CGSceneryMesh>::operator[](int index) const;

struct CGSceneryMeshes : CHBList<CGSceneryMesh> {
    CGSceneryMeshes();
    ~CGSceneryMeshes();
    void removeAll() { resize(0, CGSceneryMesh()); }
    void append(const CGSceneryMesh &mesh) { insert(m_count, 1, &mesh); }
};

template <> const CGSceneryBuffer &CHBList<CGSceneryBuffer>::operator[](int index) const;

struct CGSceneryBuffers : CHBList<CGSceneryBuffer> {
    CGSceneryBuffers();
    ~CGSceneryBuffers();
    void append(const CGSceneryBuffer &buffer) { insert(m_count, 1, &buffer); }
};

template <> const CGSceneryBuilding &CHBList<CGSceneryBuilding>::operator[](int index) const;

struct CGSceneryBuildings : CHBList<CGSceneryBuilding> {
    CGSceneryBuildings();
    ~CGSceneryBuildings();
    void append(const CGSceneryBuilding &building) { insert(m_count, 1, &building); }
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
    void append(const CGSceneryImage &image) { insert(m_count, 1, &image); }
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

struct CGSceneryGroundPoint {
    CGSceneryGroundPoint(float x, float y) : m_x(x), m_y(y) {}
    CGSceneryGroundPoint(const CGSceneryGroundPoint &other) : m_x(other.m_x), m_y(other.m_y) {}

    float m_x;
    float m_y;
};

class CGSceneryTerrain {
public:
    virtual ~CGSceneryTerrain();
    virtual int findHeight(const CGSceneryGroundPoint &place, float &height, CGSceneryNamingHint &hint);
    virtual int findHeight(const CGSceneryPlace &place, float &height, CGSceneryNamingHint &hint);
};

struct CGSceneryMaterialIndex;
struct CGSceneryLocation;
class CGSceneryAccessor;
class CGSceneryShapeReader;

class CGSceneryTile {
public:
    CGSceneryTile();
    virtual ~CGSceneryTile();

    void clear() __asm__("FUN_0936dc7c");
    void load(CGSceneryAccessor *accessor, float height) __asm__("FUN_0936f06c");
    void updateHeights(CGSceneryTerrain *terrain) const __asm__("FUN_0936be90");
    void moveBuildingMeshes() __asm__("FUN_0936c548");
    void setScale(const CGSceneryPoint &scale) __asm__("FUN_0936bc84");
    const CGSceneryBuildings &buildings() const { return m_buildings; }
    int hasSides() const { return m_visibility; }
    const CGSceneryBuffers &buffers() const { return m_buffers; }
    const CGSceneryMeshes &meshes() const { return m_meshes; }
    const CGSceneryImages &images() const { return m_images; }
    const CGSceneryPoint &origin() const { return m_origin; }
    const CGSceneryBox &box() const { return m_box; }
    const float &height() const { return m_height; }
    const CGSceneryPoint &scaledOrigin() const { return m_scaledOrigin; }
    float radius() const { return m_radius; }
    int levels() const { return m_levels; }
    void setVisibility(int visibility) { m_visibility = visibility; }
    const CGSceneryMesh &mesh(int array) const { return m_meshes[array]; }

protected:
    void collectLanduse(CGSceneryAccessor *accessor, CGSceneryMaterialIndex *materials, CGSceneryMeshes *meshes) __asm__("FUN_0936ed0c");
    void collectElement(int index, int kind, int landUse, float height, int level, CGSceneryShapeReader *reader,
                        CGSceneryMeshes &meshes, CGSceneryMaterialIndex &materials, CGSceneryLocation &location,
                        CGSceneryBox &box, CGSceneryOutlines &outlines) __asm__("FUN_0936e284");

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
    int m_levels;
    mutable float m_height;
    mutable CGSceneryNamingHint m_hint;
    int m_visibility;
};

#endif
