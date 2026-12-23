#ifndef CGTEXTILERENDERER_H
#define CGTEXTILERENDERER_H

#pragma interface

struct CGTilePoint {
    CGTilePoint() : m_x(0), m_y(0) {}
    CGTilePoint(int x, int y) : m_x(x), m_y(y) {}
    CGTilePoint(const CGTilePoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGTilePoint operator-(const CGTilePoint &other) const { return CGTilePoint(m_x - other.m_x, m_y - other.m_y); }
    CGTilePoint operator+(const CGTilePoint &other) const { return CGTilePoint(m_x + other.m_x, m_y + other.m_y); }

    int m_x;
    int m_y;
};

struct CGTileSize {
    CGTileSize() : m_width(0), m_height(0) {}
    CGTileSize(const CGTileSize &other) : m_width(other.m_width), m_height(other.m_height) {}

    int m_width;
    int m_height;
};

struct CGTileArea {
    CGTileArea();
    CGTileArea(const CGTilePoint &corner, const CGTilePoint &size);
    CGTileArea &operator=(const CGTileArea &other) __asm__("FUN_080bbd40");

    int m_values[4];
};

struct CGTileFlags {
    int reset(int value) __asm__("FUN_08049e6c");
    int isFree() const { return !(m_flags & 1); }
    int isLocked() const { return m_flags >> 3 & 1; }

    unsigned m_flags;
};

struct CGTextureTile {
    int m_texture;
    CGTileArea m_area;
    CGTileFlags m_flags;
};

struct CGTextureTileList {
    CGTextureTileList();
    CGTextureTile &at(int index) __asm__("FUN_09323bf0");
    const CGTextureTile &at(int index) const __asm__("FUN_09323e1c");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTextureTile *m_data;
    int m_default[6];
};

struct CGTileIndexList {
    CGTileIndexList(int capacity);

    int m_values[4];
};

class CGOpenGLState;
class CGOpenGLSurface {
public:
    char m_0[8];
    int m_lock;
};
class CGOpenGLContext;

extern CGOpenGLState openGLState __asm__("d_09d0b444");
extern const char s_25DMap[] __asm__("d_09d8a62c");

void beginOpenGL(CGOpenGLState *state, const char *name) __asm__("FUN_08cf74ac");
void endOpenGL(CGOpenGLState *state) __asm__("FUN_08cf67f4");
void lockSurface(int *lock) __asm__("FUN_08d0f5f0");
void unlockSurface(int *lock) __asm__("FUN_08d0f6b0");
void makeCurrent(CGOpenGLContext *context, CGOpenGLSurface *surface) __asm__("FUN_08d08be4");
void releaseCurrent(CGOpenGLContext *context) __asm__("FUN_08d07e38");

struct CGOpenGLScope {
    CGOpenGLScope() { beginOpenGL(&openGLState, s_25DMap); }
    ~CGOpenGLScope() { endOpenGL(&openGLState); }
};

class CGTexTileRenderer {
public:
    CGTexTileRenderer(CGOpenGLContext *context, int unused, CGOpenGLSurface *surface);
    virtual ~CGTexTileRenderer();
    int getBorderSize() const __asm__("FUN_093234e8");
    static int floorDivide(int value, int size) __asm__("FUN_093239a8");
    CGTilePoint tileAt(const CGTilePoint &point) const __asm__("FUN_093239d8");
    CGTileSize tileSize() const __asm__("FUN_09323a54");
    int tileIndex(const CGTilePoint &tile) const __asm__("FUN_09323a6c");
    void releaseTextures() __asm__("FUN_09323cc8");
    void recreateTextures() __asm__("FUN_0932425c");
    void releasePendingTextures() __asm__("FUN_09323d44");
    int findFreeTile() const __asm__("FUN_09323e54");
    void resetTile(int index) __asm__("FUN_09323eb4");

private:
    void deleteBufferTextures() __asm__("FUN_09323c28");
    void createBufferTextures() __asm__("FUN_0932407c");

    CGOpenGLContext *m_context;
    int m_isReady;
    CGOpenGLSurface *m_surface;
    int m_textureSize;
    CGTileSize m_tileSize;
    CGTileArea m_viewArea;
    CGTextureTileList m_tiles;
    int m_visibleTiles;
    int m_maxTiles;
    int m_gridSize;
    CGTilePoint m_gridOrigin;
    CGTilePoint m_firstTile;
    CGTileIndexList m_grid;
    int m_borderBits;
    int m_frame;
    int m_firstDirty;
    int m_lastDirty;
    int m_releasePending;
};

#endif
