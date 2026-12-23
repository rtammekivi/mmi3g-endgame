#ifndef CGSCENERYTILE_H
#define CGSCENERYTILE_H

#pragma interface

#include "CGSceneryGeometry.h"

struct CGSceneryMeshes : CHBList<CGSceneryMesh> {
    CGSceneryMeshes();
    ~CGSceneryMeshes();
    void removeAll() { resize(0, CGSceneryMesh()); }
};

struct CGSceneryBuffers : CHBList<CGSceneryBuffer> {
    CGSceneryBuffers();
    ~CGSceneryBuffers();
};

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

struct CGSceneryImages : CHBList<CGSceneryImage> {
    CGSceneryImages();
    ~CGSceneryImages();
};

struct CGSceneryTileId {
    CGSceneryTileId() : m_layer(0), m_tile(0) {}

    int m_layer;
    int m_tile;
};

class CGSceneryTile {
public:
    CGSceneryTile();
    virtual ~CGSceneryTile();

    void clear() __asm__("FUN_0936dc7c");
    void setScale(const CGSceneryPoint &scale) __asm__("FUN_0936bc84");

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
    float m_height;
    CGSceneryNamingHint m_hint;
    int m_240;
};

#endif
