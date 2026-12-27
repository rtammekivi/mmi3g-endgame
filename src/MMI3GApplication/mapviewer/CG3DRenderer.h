#ifndef CG3DRENDERER_H
#define CG3DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CHBTrace.h"

extern const char fileCG3DRenderer[] __asm__("s_09a0a6d0");

struct SG3DCell {
    SG3DCell(int x, int y) : m_x(x), m_y(y) {}
    SG3DCell(const SG3DCell &other) : m_x(other.m_x), m_y(other.m_y) {}
    const int &x() const { return m_x; }
    const int &y() const { return m_y; }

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
    SG3DPoint(const SG3DPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    SG3DPoint(const SG3DCell &cell) : m_x(cell.m_x), m_y(cell.m_y) {}
    int x() const { return m_x; }
    int y() const { return m_y; }
    int operator==(const SG3DPoint &other) const { return m_x == other.m_x && m_y == other.m_y; }
    SG3DPoint &operator=(const SG3DPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

class CG3DCellList : public CHBList<SG3DPoint> {
public:
    int find(const SG3DPoint &cell) const __asm__("FUN_092f4e70");
};

struct SG3DMeshIndex {
    SG3DMeshIndex();
    SG3DMeshIndex(const SG3DPoint &cell, int level);
    ~SG3DMeshIndex() {}
    SG3DMeshIndex &operator=(const SG3DMeshIndex &other)
    {
        m_cell = other.m_cell;
        m_level = other.m_level;
        return *this;
    }

    int isValid() const __asm__("FUN_093524c4");
    int x() const { return m_cell.m_x; }
    int y() const { return m_cell.m_y; }
    int level() const { return m_level; }
    void coarsen(int levels) __asm__("FUN_0935241e");

    SG3DPoint m_cell;
    int m_level;
};

template <> const SG3DMeshIndex &CHBList<SG3DMeshIndex>::operator[](int index) const;

class CG3DMeshIndexList : public CHBList<SG3DMeshIndex> {
public:
    int insertSorted(const SG3DMeshIndex &index) __asm__("FUN_09300164");
    int find(const SG3DMeshIndex &index) const __asm__("FUN_092fc094");
    void remove(const SG3DMeshIndex &index) __asm__("FUN_09300954");
};

struct SG3DVertex {
    enum { Size = 4 };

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
    SG3DVertex(const SG3DVertex &other)
    {
        for (int i = 0; i < Size; i++)
            m_values[i] = other[i];
    }
    SG3DVertex()
    {
        for (int i = 0; i < Size; i++)
            m_values[i] = 0;
    }
    SG3DVertex &operator=(const SG3DVertex &other)
    {
        if (&other != this) {
            for (int i = 0; i < Size; i++)
                m_values[i] = other[i];
        }
        return *this;
    }
    const double &operator[](unsigned index) const
    {
        if (index >= Size)
            hbAssertFailed(331, fileCG3DRenderer);
        return m_values[index];
    }
    SG3DVertex operator-(const SG3DVertex &other) const __asm__("FUN_092f503c");
    double x() const { return m_values[0]; }
    double y() const { return m_values[1]; }
    double z() const { return m_values[2]; }
    inline SG3DVertex difference(const SG3DVertex &other) const;
    inline SG3DVertex cross(const SG3DVertex &other) const;
    inline double dot(const SG3DVertex &other) const;
    inline void normalize();
    inline SG3DVertex negated() const;
    inline SG3DVertex operator+(const SG3DVertex &other) const;
    inline SG3DVertex operator*(double factor) const;
    inline SG3DVertex operator-() const;
    inline SG3DVertex &operator*=(const SG3DVertex &other);

    double m_values[Size];
};

struct SG3DTile {
    enum { Loaded = 1, Visible = 2, Hidden = 4, Locked = 16, Changed = 32 };

    SG3DTile() : m_position(0, 0) {}
    ~SG3DTile() {}
    SG3DTile &operator=(const SG3DTile &other)
    {
        m_position = other.m_position;
        m_flags = other.m_flags;
        m_state = other.m_state;
        m_textureState = other.m_textureState;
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
    int isLoaded() const { return m_flags & Loaded; }
    int isUnlocked() const { return !(m_flags >> 4 & 1); }
    int isUnloaded() const { return !(m_flags & Loaded); }
    int isVisible() const { return m_flags >> 1 & 1; }
    int isUnchecked() const { return !(m_flags >> 1 & 1); }
    int isHidden() const { return m_flags >> 2 & 1; }
    int isTriangulated() const { return !(m_flags >> 5 & 1); }

    SGGlobePosition m_position;
    unsigned m_flags;
    int m_state;
    int m_textureState;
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
    CG3DTileList();
    ~CG3DTileList();
    const SG3DTile &operator[](int index) const __asm__("FUN_092f9690");
    SG3DTile &operator[](int index) __asm__("FUN_092f759c");
};

class CG3DTextureIds {
public:
    CG3DTextureIds();
    void resize(int count, const unsigned &id) __asm__("FUN_0814b1e0");
    ~CG3DTextureIds();
    int count() const { return m_count; }
    unsigned &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

struct SGFogStyle;

class CG3DCamera : public CGGlobeProjection {
public:
    float angle() const __asm__("FUN_09334eea");
    const double *viewMatrix() const __asm__("FUN_09334d26");
    float visibleLength() const __asm__("FUN_09335c4c");
    float nearDistance() const __asm__("FUN_09334ec8");
    const SGGlobeWindow &window() const { return m_window; }
    const SGGlobePosition &offset() const { return m_offset; }

    int m_0[40];
    SGGlobeWindow m_window;
    int m_176[16];
    float m_scale;
    SGGlobePosition m_offset;
    int m_260[3];
    float m_pixelRatio;
};

struct SG3DTerrainArea {
    CScreenPoint origin() const { return CScreenPoint(m_left, m_top); }
    CScreenSize size() const { return CScreenSize(m_right - m_left, m_bottom - m_top); }

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct SG3DTerrainData {
    int m_0[3];
    SG3DTerrainArea m_area;
};

class CG3DTerrain {
public:
    CG3DTerrain(int configuration);
    int levelCount(unsigned short &count) const __asm__("FUN_09353844");
    void setLocked(int isLocked) __asm__("FUN_09353a54");
    int reset() __asm__("FUN_09353a3c");
    int area(CScreenRect &area) const
    {
        int error = 1;
        pthread_mutex_lock((CHBMutex *)m_mutex);
        if (m_data) {
            const SG3DTerrainArea &bounds = m_data->m_area;
            area = CScreenRect(bounds.origin(), bounds.size());
            error = 0;
        }
        pthread_mutex_unlock((CHBMutex *)m_mutex);
        return error;
    }
    int cornerCount(int &count) const
    {
        int error = 1;
        pthread_mutex_lock((CHBMutex *)m_mutex);
        if (m_data) {
            unsigned short levels;
            if (!levelCount(levels)) {
                count = (1 << levels) + 1;
                error = 0;
            }
        }
        pthread_mutex_unlock((CHBMutex *)m_mutex);
        return error;
    }

private:
    int m_0[8];
    SG3DTerrainData *m_data;
    mutable int m_mutex[2];
    int m_44[3];
    int m_56[33];
};

typedef CHBList<SG3DTile *> CG3DTilePointers;

template <> void CG3DTilePointers::insert(int index, int count, SG3DTile *const *values);
int findTile(const CG3DTilePointers *tiles, SG3DTile *const *tile) __asm__("FUN_092f4f10");

struct SG3DHeights;

class CG3DMeshSource {
public:
    CG3DMeshSource(CG3DTerrain *terrain, int count)
    {
        corners(m_corners[0], 0, count);
        corners(m_corners[1], 1, count);
        corners(m_corners[2], 2, count);
        corners(m_corners[3], 3, count);
        m_terrain = terrain;
    }
    static void corners(SGGlobeCorner *corners, unsigned quadrant, unsigned size) __asm__("FUN_092e03ec");
    void fill(SG3DHeights &heights, const SG3DMeshIndex &index) __asm__("FUN_093549fc");
    float error(const SGGlobeVector &position, const SG3DMeshIndex &index) __asm__("FUN_09355058");

    SGGlobeCorner m_corners[4][4];
    CG3DTerrain *m_terrain;
    int m_260;
    int m_isFilled;
};

class CG3DVertexCounts {
public:
    CG3DVertexCounts();
    void reserve(int count) __asm__("FUN_0816950c");
    void resize(int count, const float &value) __asm__("FUN_0855f058");
    ~CG3DVertexCounts();
    int count() const { return m_count; }
    float &operator[](int index) __asm__("FUN_081139e0");

private:
    int m_count;
    int m_4[3];
};

class CG3DIndices {
public:
    CG3DIndices(unsigned size);
    ~CG3DIndices() { operator delete(m_data); }

private:
    void *m_data;
};


struct SG3DPlane {
    SG3DPlane() : m_distance(0) {}
    ~SG3DPlane() {}
    inline void set(const SG3DVertex &normal, const SG3DVertex &origin);
    void set(const SG3DVertex &first, const SG3DVertex &origin, const SG3DVertex &second) __asm__("FUN_092fc170");

    SG3DVertex m_normal;
    SG3DVertex m_origin;
    double m_distance;
};

class CG3DFrustum {
public:
    enum { PlaneCount = 6 };

    CG3DFrustum();
    ~CG3DFrustum() {}
    int isVisible(const SG3DVertex &point, double margin) const __asm__("FUN_092fc10c");
    void setScale(const SG3DVertex &scale) __asm__("FUN_092fa650");
    void setView(const SG3DVertex &eye, const SG3DVertex &direction, const SG3DVertex &up) __asm__("FUN_092fc498");
    inline void setPerspective(double angle, double aspect, double nearPlane, double farPlane);
    void setDepthPlanes(const SG3DVertex &direction, const SG3DVertex &farPoint) __asm__("FUN_092fd9b0");

private:
    SG3DPlane m_planes[PlaneCount];
    SGGlobePosition m_nearSize;
    SGGlobePosition m_farSize;
    double m_near;
    double m_far;
    SG3DVertex m_origin;
    SG3DVertex m_scale;
    SGGlobePosition m_offset;
};

struct SG3DHint {
    const long long &value() const { return *(const long long *)this; }

    float m_height;
    short m_tile;
    signed char m_state;
    signed char m_level;
};

struct SG3DViewChanges {
    SG3DViewChanges() : m_flags(0) {}
    unsigned flags() const { return m_flags; }

    unsigned m_flags;
};

struct SG3DHeightVertex {
    int m_0[5];
    float m_x;
    float m_y;
    float m_z;
};

class CG3DModelView {
public:
    CG3DModelView(void *mutex);
    ~CG3DModelView();
    void close() __asm__("FUN_09321094");

private:
    int m_0;
};

struct SG3DGrid {
    SG3DGrid(int columns, int rows) : m_columns(columns), m_rows(rows) {}
    void set(int columns, int rows)
    {
        m_columns = columns;
        m_rows = rows;
    }
    int columns() const { return m_columns; }
    int rows() const { return m_rows; }
    int count() const { return m_columns * m_rows; }

    int m_columns;
    int m_rows;
};

struct SG3DHeights {
    SG3DHeights(const SG3DPoint &size, int cellSize);
    ~SG3DHeights();
    int isValid(const SG3DMeshIndex &index) const __asm__("FUN_093535c4");
    void prepare(const SG3DMeshIndex &index) __asm__("FUN_09353640");
    void setValid(const SG3DMeshIndex &index) __asm__("FUN_093536c4");
    float at(int x, int y) const { return m_heights[(x & m_maskX) + (y & m_maskY) * m_rowLength]; }

    int m_rowLength;
    int m_4[8];
    float *m_heights;
    int m_maskX;
    int m_maskY;
    float m_scale;
};

class CGGRTilePointers;
struct SG3DNamingRequest;
class CGFaceRenderer;

class CG3DRenderer : public CGGlobeRendererBase, public CGGlobeListener {
public:
    CG3DRenderer(CGImageFactory *factory, void *bufferMutex, CGAGLQnx *graphics, void *images, int bufferKind, int unknown, CGSurfaceQnx *device,
        SGGlobeTarget *target, CGSurfaceQnx *painter, CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner,
        int textureLength, int stripeCount, int isDrawingUnloaded);
    virtual ~CG3DRenderer();
    virtual int scroll(const SGGlobeVector &distance);
    virtual void scroll(const SGGlobePoint &distance, float &height) __asm__("FUN_092f5d78");

    void tileSize(double &width, double &height, int level) const __asm__("FUN_092f4b84");
    SGGlobeVector toTile(const SGGlobeVector &position, const SG3DTilePosition &tile) const __asm__("FUN_092f4c08");
    SG3DCell cellAt(const SGGlobeVector &position, int level) const __asm__("FUN_092f4c94");
    void reset(SG3DTile &tile) const __asm__("FUN_092f4dec");
    int wrap(int value, int count) const __asm__("FUN_092f4e3c") __attribute__((const));
    SG3DVertex vertexAt(const SG3DPoint &point, int step) const __asm__("FUN_092f4f40");
    const float &currentScale() const { return m_heightScale; }
    float &nextScale() { return m_nextHeightScale; }
    int isFlat() const { return m_isFlat; }
    int isInside(const SG3DTile &tile) const
    {
        const SG3DPoint &cell = tile.m_cell;
        if (cell.m_x < 0 || cell.m_y < 0)
            return 0;
        if (tile.m_level < 0)
            return 0;
        return !m_isFlat && cell.m_x < 1 << tile.m_level && cell.m_y < 1 << tile.m_level;
    }
    float heightScale() const { return m_scale * m_heightFactor * m_heightScale; }
    int heightAt(float &height, SGGlobeVector position, const SG3DHeightVertex *vertices, int count) const __asm__("FUN_092f5e4c");
    int heightAt(float &height, SGGlobeVector position, const SG3DTile &tile, int isCoarse) const __asm__("FUN_092f6174");
    int heightAt(float &height, SGGlobeVector position) const __asm__("FUN_092f96c8");
    float heightOffset(float &height, float &tunnelHeight) __asm__("FUN_092f97bc");
    void updateHeightScale() __asm__("FUN_092f9a54");
    long long heightHint(const SG3DCell &cell) const __asm__("FUN_092fa234");
    int heightAt(const SGGlobeVector &position, float &height, SG3DHint &hint) const __asm__("FUN_092fa2e4");
    void updateBufferedRect(const SGGlobeHeightArea &area) __asm__("FUN_092f950c");
    float cameraDistance(const CG3DCamera &camera) const __asm__("FUN_092f50a4");
    int tileIndex(const SG3DCell &cell) const __asm__("FUN_092f5dfc");
    const SG3DTile &tileAt(const SG3DCell &cell) const { return m_tiles[tileIndex(cell)]; }
    void loadedTiles(CG3DMeshIndexList &indices) const __asm__("FUN_09300200");
    void clear() __asm__("FUN_092f64cc");
    void toMap(SGGlobePoint &point) const __asm__("FUN_092f6630");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_092f66a4");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_092f6718");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_092f67c0");
    void updateHeight(const CGGlobeCamera &camera, float scale) __asm__("FUN_092fa098");
    void setViewType(unsigned type) __asm__("FUN_092f68b8");
    void setVisible(const SGGlobePosition &topLeft, const SGGlobePosition &bottomRight, int isVisible) __asm__("FUN_092f75d4");
    void setVisible(const SGGlobeWindow &window) __asm__("FUN_092f76ec");
    void unlockTiles(const CG3DCamera *camera, double scale) __asm__("FUN_092f7748");
    void deleteTextures() __asm__("FUN_092f77f0");
    void freeGraphicMemory() __asm__("FUN_092f78b0");
    void allocateGraphicMemory() __asm__("FUN_092f88e0");
    void prepareSurface() __asm__("FUN_092f4940");
    void createTerrain(int configuration) __asm__("FUN_092f4a84");
    void createBuffer() __asm__("FUN_092f4adc");
    void initialize() __asm__("FUN_092f8c3c");
    void initializeTerrain() __asm__("FUN_092fb03c");
    void createTiles() __asm__("FUN_092f836c");
    void resetTiles() __asm__("FUN_092f7798");
    float tilt(const CG3DCamera *camera) const __asm__("FUN_092f4ee4");
    void setLight() __asm__("FUN_092f621c");
    void drawModels() __asm__("FUN_092fdd34");
    void triangulateTerrain(const CGGlobeCamera &camera) __asm__("FUN_09300ab4");
    void updateFrustum(const CGGlobeCamera &camera);
    void selectMeshTiles(CG3DTilePointers &tiles, CG3DMeshIndexList &meshes, const CG3DMeshIndexList &indices) __asm__("FUN_092ffea8");
    void setupFog(float distance) __asm__("FUN_092f5104");
    void enableFog() __asm__("FUN_092f5940");
    void disableFog() __asm__("FUN_092f5ab0");
    void calculateFrustum(const CG3DCamera &camera, float &distance, float &left, float &right, float &bottom, float &top, float &near, float &far) const
        __asm__("FUN_092f5c00");
    void updateTextureArea(const CG3DCamera &camera, float distance, float bottom, float top, float near, float far) __asm__("FUN_092f9278");
    void beginProjection(int isScaled, float distance, float left, float right, float bottom, float top, float near, float far) __asm__("FUN_092f9d74");
    int levelFor(const CG3DCamera &camera) __asm__("FUN_092f8e5c");
    void sleep() __asm__("FUN_092f7a24");
    void wakeUp() __asm__("FUN_092f8b38");
    void addNeighbours(const CG3DMeshIndexList &indices, CG3DMeshIndexList &neighbours) const __asm__("FUN_0930098c");
    int fillArrays(const CG3DMeshIndexList &indices) __asm__("FUN_092fa7fc");
    void selectTiles(CG3DTilePointers &tiles, CG3DMeshIndexList &indices) __asm__("FUN_09300690");
    void checkDilation(CG3DTilePointers &tiles, CG3DMeshIndexList &meshes, const CG3DMeshIndexList &indices, const CG3DFrustum &frustum) __asm__("FUN_0930027c");
    int isAreaCovered(const SGPolygonTile *const *tiles, unsigned count) const __asm__("FUN_092f69c0");
    void addImage(SGRendererImage *image) __asm__("FUN_09301870");
    void removeImage(SGRendererImage *image) __asm__("FUN_092ff834");
    float scaleToLoadData(float scale) const __asm__("FUN_092f6b64");
    int allocateTexture(const SGTextureSize &size) __asm__("FUN_092f6ab4");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CG3DCamera &camera, float stretch) __asm__("FUN_092ff2c0");
    void doNaming(CGGlobeBuffer *tiles, int count, const SGGlobePoint &offset, unsigned zoom, int isQuickDraw, const SG3DNamingRequest &request,
        const CGGlobeCamera &camera, int textureSize, int listener, int isShared) __asm__("FUN_09304274");
    void render(const SGGlobeHeightArea &area, unsigned count, CGGRTile *const *tiles, const CGGlobeCamera *camera, unsigned changes)
        __asm__("FUN_09304784");
    int renderTiles(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *camera, int unknown, int isRedrawForced, SGGlobeStyles *styles)
        __asm__("FUN_09304ec4");
    int renderStripes(const CGGRTilePointers &tiles, const CG3DCellList &cells, float scale, const SG3DViewChanges &changes, int kind, int isFinal,
        signed char &remaining) __asm__("FUN_09301bd0");
    void drawTerrain() __asm__("FUN_092f7fc4");
    void finishRender() __asm__("FUN_092fe028");
    void doTriangulation(const CG3DTilePointers &tiles, int isFast) __asm__("FUN_092ffa20");
    int makeDummyDrawArrays(SG3DTile *tile, int isCoarse) __asm__("FUN_092f7b28");
    int makeDrawArraysFromSoar(SG3DTile *tile, int isFast) __asm__("FUN_092faa84");
    int drawTexturedFaces(const SGFaceCenter &center, float radius, float depth) __asm__("FUN_092fb9c8");

private:
    int isNaming() const { return const_cast<const volatile int &>(m_4524); }

    CGGlobeSurfaces m_surfaces;
    CG3DTextureIds m_ids;
    SGGlobePixelRect m_textureArea;
    int m_nearWidth;
    int m_textureLength;
    SG3DGrid m_grid;
    SGGlobePosition m_stripeSize;
    CG3DTileList m_tiles;
    float m_3492;
    float m_scaledHeight;
    CG3DCamera *m_projection;
    CGGlobeCamera m_camera;
    double m_tileWidth;
    double m_tileHeight;
    int m_3796;
    float m_depth;
    CG3DVertexCounts m_vertexCounts;
    SGGlobeHeightArea m_heightArea;
    CGGlobeTileList m_visibleTiles;
    float m_height;
    float m_mapScale;
    float m_scale;
    int m_level;
    int m_viewScale;
    unsigned m_shadowTexture;
    CG3DMeshSource *m_meshSource;
    SGGlobeRectState m_rectState;
    int m_3912;
    CG3DTerrain *m_terrain;
    float m_lightX;
    float m_lightY;
    float m_lightZ;
    float m_lightW;
    int m_cornerCount;
    int m_borderCount;
    int m_buffer;
    int m_fogKind;
    int m_hasBuffer;
    float m_3956;
    float m_3960;
    SGGlobeTarget *m_device;
    int m_isPerspective;
    int m_hasLevels;
    int m_firstLevel;
    int m_lastLevel;
    SGGlobeLayers m_layers;
    int m_4200[16];
    SGGlobeTarget m_target;
    int m_buffered;
    unsigned m_4420;
    CG3DIndices m_indices;
    CGGlobeBuffer *m_4428;
    int m_4432;
    float m_heightFactor;
    int m_isStreamed;
    unsigned m_fogTexture;
    const SGFogStyle *m_fogStyle;
    SG3DHeights m_heights;
    int m_isCoarse;
    CG3DModelView m_modelView;
    void *m_bufferMutex;
    CGSyncMutex m_mutex;
    int m_4524;
    CG3DFrustum m_frustum;
    float m_5088;
    CGFaceRenderer *m_faceRenderer;
    int m_isFlat;
    int m_isDrawing;
    int m_isImageListChanged;
    int m_stripeCount;
    int m_isDrawingUnloaded;
    float m_heightScale;
    float m_nextHeightScale;
    float m_tunnelHeight;
    int m_5128;
    SG3DViewChanges m_viewChanges;
};

#endif
