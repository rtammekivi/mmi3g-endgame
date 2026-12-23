#ifndef CG3DRENDERER_H
#define CG3DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"

struct SG3DCell {
    SG3DCell(int x, int y) : m_x(x), m_y(y) {}
    SG3DCell(const SG3DCell &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

struct SG3DTilePosition {
    int m_x;
    int m_y;
    int m_level;
};

struct SG3DPoint {
    SG3DPoint() : m_x(0), m_y(0) {}
    SG3DPoint(int x, int y) : m_x(x), m_y(y) {}
    SG3DPoint &operator=(const SG3DPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct SG3DVertex {
    SG3DVertex(double x, double y, double z)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = 1;
    }
    SG3DVertex(double x, double y, double z, double w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    SG3DVertex(const SG3DVertex &other);
    SG3DVertex operator-(const SG3DVertex &other) const __asm__("FUN_092f503c");

    double m_values[4];
};

struct SG3DTile {
    enum { Loaded = 1, Visible = 2, Hidden = 4, Locked = 16 };

    ~SG3DTile() {}
    SG3DTile &operator=(const SG3DTile &other)
    {
        m_position = other.m_position;
        m_flags = other.m_flags;
        m_20 = other.m_20;
        m_vertices = other.m_vertices;
        m_28 = other.m_28;
        m_32 = other.m_32;
        m_36 = other.m_36;
        m_40 = other.m_40;
        m_44 = other.m_44;
        m_cell = other.m_cell;
        m_level = other.m_level;
        m_60 = other.m_60;
        m_64 = other.m_64;
        return *this;
    }
    int isUnlocked() const { return !(m_flags >> 4 & 1); }

    SGGlobePosition m_position;
    unsigned m_flags;
    int m_20;
    void *m_vertices;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    SG3DPoint m_cell;
    int m_level;
    int m_60;
    int m_64;
};

class CG3DTileList : public CHBList<SG3DTile> {
public:
    ~CG3DTileList();
    SG3DTile &operator[](int index) __asm__("FUN_092f759c");
};

class CG3DTextureIds {
public:
    ~CG3DTextureIds();
    int count() const { return m_count; }
    unsigned &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CG3DCamera : public CGGlobeProjection {
public:
    float angle() const __asm__("FUN_09334eea");
    float nearDistance() const __asm__("FUN_09334ec8");
    const SGGlobeWindow &window() const { return m_window; }
    const SGGlobePosition &offset() const { return m_offset; }

    int m_0[40];
    SGGlobeWindow m_window;
    int m_176[17];
    SGGlobePosition m_offset;
};

class CG3DFog;

class CG3DVertexCounts {
public:
    ~CG3DVertexCounts();
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CG3DIndices {
public:
    ~CG3DIndices() { operator delete(m_data); }

private:
    void *m_data;
};

class CG3DMutex {
public:
    ~CG3DMutex();

private:
    int m_0[3];
};

struct SG3DSurface {
    int m_0;
    int m_surface;
};

struct SG3DNameArea {
    ~SG3DNameArea() {}

    int m_0[18];
};

struct SG3DNameAreas {
    ~SG3DNameAreas() {}

    SG3DNameArea m_areas[6];
};

class CG3DModelView {
public:
    ~CG3DModelView();
    void close() __asm__("FUN_09321094");

private:
    int m_0[2];
};

struct SG3DGrid {
    int columns() const { return m_columns; }
    int rows() const { return m_rows; }
    int count() const { return m_columns * m_rows; }

    int m_columns;
    int m_rows;
};

struct SG3DHeights {
    ~SG3DHeights();
    float at(int x, int y) const { return m_heights[(x & m_maskX) + (y & m_maskY) * m_rowLength]; }

    int m_rowLength;
    int m_4[8];
    float *m_heights;
    int m_maskX;
    int m_maskY;
    int m_48[2];
};

class CG3DRenderer : public CGGlobeRendererBase, public CGGlobeListener {
public:
    virtual ~CG3DRenderer();
    virtual int scroll(const SGGlobeVector &distance);
    virtual void scroll(const SGGlobePoint &distance, float &height) __asm__("FUN_092f5d78");

    void tileSize(double &width, double &height, int level) const __asm__("FUN_092f4b84");
    SGGlobeVector toTile(const SGGlobeVector &position, const SG3DTilePosition &tile) const __asm__("FUN_092f4c08");
    SG3DCell cellAt(const SGGlobeVector &position, int level) const __asm__("FUN_092f4c94");
    void reset(SG3DTile &tile) const __asm__("FUN_092f4dec");
    int wrap(int value, int count) const __asm__("FUN_092f4e3c");
    SG3DVertex vertexAt(const SGGlobePoint &point, int step) const __asm__("FUN_092f4f40");
    float cameraDistance(const CG3DCamera &camera) const __asm__("FUN_092f50a4");
    int tileIndex(const SGGlobePoint &cell) const __asm__("FUN_092f5dfc");
    void clear() __asm__("FUN_092f64cc");
    void toMap(SGGlobePoint &point) const __asm__("FUN_092f6630");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_092f66a4");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_092f6718");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_092f67c0");
    void setViewType(unsigned type) __asm__("FUN_092f68b8");
    void setVisible(const SGGlobePosition &topLeft, const SGGlobePosition &bottomRight, int isVisible) __asm__("FUN_092f75d4");
    void setVisible(const SGGlobeWindow &window) __asm__("FUN_092f76ec");
    void unlockTiles() __asm__("FUN_092f7748");
    void deleteTextures() __asm__("FUN_092f77f0");
    void freeGraphicMemory() __asm__("FUN_092f78b0");
    void allocateGraphicMemory() __asm__("FUN_092f88e0");
    void prepareSurface() __asm__("FUN_092f4940");
    void createFog(int configuration) __asm__("FUN_092f4a84");
    void createBuffer() __asm__("FUN_092f4adc");
    void initialize() __asm__("FUN_092f8c3c");
    void createTiles() __asm__("FUN_092f836c");
    void resetTiles() __asm__("FUN_092f7798");
    float tilt(const CG3DCamera *camera) const __asm__("FUN_092f4ee4");
    void enableFog() __asm__("FUN_092f5940");
    void disableFog() __asm__("FUN_092f5ab0");
    void calculateFrustum(const CG3DCamera &camera, float &distance, float &left, float &right, float &bottom, float &top, float &near, float &far) const
        __asm__("FUN_092f5c00");
    void sleep() __asm__("FUN_092f7a24");
    void wakeUp() __asm__("FUN_092f8b38");

private:
    CGGlobeSurfaces m_surfaces;
    CG3DTextureIds m_ids;
    int m_3364[5];
    int m_textureLength;
    SG3DGrid m_grid;
    int m_3396[4];
    CG3DTileList m_tiles;
    int m_3492[2];
    CG3DCamera *m_projection;
    CGGlobeCamera m_camera;
    double m_tileWidth;
    double m_tileHeight;
    int m_3796[2];
    CG3DVertexCounts m_vertexCounts;
    SGGlobeHeightArea m_heightArea;
    CGGlobeTileList m_visibleTiles;
    int m_3852[2];
    float m_scale;
    int m_level;
    int m_3868;
    unsigned m_shadowTexture;
    void *m_vertices;
    int m_3880[4];
    CGGlobeBufferedRect m_bufferedRect;
    int m_3912;
    CG3DFog *m_fog;
    float m_lightX;
    float m_lightY;
    float m_lightZ;
    int m_3932[3];
    int m_buffer;
    int m_fogKind;
    int m_hasBuffer;
    int m_3956[2];
    SGGlobeTarget *m_device;
    int m_isPerspective;
    int m_3972[3];
    SGGlobeLayers m_layers;
    int m_4200[16];
    SGGlobeTarget m_target;
    int m_4296[29];
    SG3DSurface m_buffered;
    int m_4420;
    CG3DIndices m_indices;
    int m_4428[2];
    float m_heightFactor;
    int m_4440;
    int m_fogTexture;
    int m_4448;
    SG3DHeights m_heights;
    CG3DModelView m_modelView;
    CG3DMutex m_mutex;
    SG3DNameAreas m_nameAreas;
    int m_4960[39];
    float m_heightScale;
};

#endif
