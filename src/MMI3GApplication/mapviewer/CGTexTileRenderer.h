#ifndef CGTEXTILERENDERER_H
#define CGTEXTILERENDERER_H

#pragma interface

struct CGTilePoint {
    CGTilePoint() : m_x(0), m_y(0) {}
    CGTilePoint(int x, int y) : m_x(x), m_y(y) {}
    CGTilePoint(const CGTilePoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGTilePoint &operator=(const CGTilePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CGTilePoint operator-(const CGTilePoint &other) const { return CGTilePoint(m_x - other.m_x, m_y - other.m_y); }
    int x() const { return m_x; }
    int y() const { return m_y; }
    void setX(int x) { m_x = x; }
    void setY(int y) { m_y = y; }
    int operator==(const CGTilePoint &other) const { return x() == other.x() && y() == other.y(); }
    CGTilePoint operator+(const CGTilePoint &other) const { return CGTilePoint(m_x + other.m_x, m_y + other.m_y); }

    int m_x;
    int m_y;
};

struct CGTileSize {
    CGTileSize() : m_width(0), m_height(0) {}
    CGTileSize(const CGTileSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    CGTileSize &operator=(const CGTileSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }
    int width() const { return m_width; }
    int height() const { return m_height; }
    void setWidth(int width) { m_width = width; }
    void setHeight(int height) { m_height = height; }

    int m_width;
    int m_height;
};

struct CGTileArea {
    CGTileArea();
    CGTileArea(const CGTilePoint &corner, const CGTilePoint &size);
    CGTileArea(const CGTileArea &other);
    CGTileArea &operator=(const CGTileArea &other) __asm__("FUN_080bbd40");
    CGTileArea &moveBy(const CGTilePoint &offset) __asm__("FUN_08d563fc");
    CGTileArea &intersect(const CGTileArea &other) __asm__("FUN_08d51ac0");
    CGTileArea &normalize() __asm__("FUN_080bc260");
    CGTilePoint corner() const { return m_corner; }
    CGTilePoint end() const { return CGTilePoint(right(), bottom()); }
    int width() const { return m_size.m_width; }
    int height() const { return m_size.m_height; }
    int left() const { return m_corner.m_x; }
    int top() const { return m_corner.m_y; }
    int right() const { return m_corner.x() + size().width(); }
    int bottom() const { return m_corner.y() + size().height(); }
    const CGTileSize &size() const { return m_size; }
    void setCorner(const CGTilePoint &corner) { m_corner = corner; }
    void set(const CGTilePoint &corner, const CGTileSize &size)
    {
        m_corner = corner;
        m_size = size;
        normalize();
    }
    void setWidth(int width)
    {
        m_size.setWidth(width);
        normalize();
    }
    void setHeight(int height)
    {
        m_size.setHeight(height);
        normalize();
    }

    CGTilePoint m_corner;
    CGTileSize m_size;
};

struct CGTileFlags {
    int set(int value) __asm__("FUN_0804b36c");
    int reset(int value) __asm__("FUN_08049e6c");
    int isFree() const { return !(m_flags & 1); }
    int isLocked() const { return m_flags >> 3 & 1; }

    unsigned m_flags;
};

struct CGTextureTile {
    CGTextureTile();
    int isUsed() const __asm__("FUN_093233d0");
    bool isNeeded() const { return m_flags.m_flags & 2; }

    unsigned m_texture;
    CGTileArea m_area;
    CGTileFlags m_flags;
};

struct CGTextureTileList {
    CGTextureTileList();
    CGTextureTile &at(int index) __asm__("FUN_09323bf0");
    CGTextureTile &operator[](int index) { return at(index); }
    const CGTextureTile &at(int index) const __asm__("FUN_09323e1c");
    const CGTextureTile &operator[](int index) const { return at(index); }
    void resize(int n, const CGTextureTile &fill) __asm__("FUN_09324fac");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTextureTile *m_data;
    int m_default[6];
};

struct CGTileIndexList {
    CGTileIndexList(int capacity);
    int &at(int index) __asm__("FUN_08073230");
    int &operator[](int index) { return at(index); }
    const int &at(int index) const __asm__("FUN_080a0610");
    const int &operator[](int index) const { return at(index); }
    void insert(int index, int n, const int *values) __asm__("FUN_0806dee8");
    void append(const int &value) { insert(m_count, 1, &value); }
    int count() const { return m_count; }

    int m_count;
    int m_values[3];
};

struct CGTileVector {
    CGTileVector() {}
    CGTileVector(float x, float y) : m_x(x), m_y(y) {}
    CGTileVector(const CGTileVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGTileVector operator-(const CGTileVector &other) const { return CGTileVector(m_x - other.m_x, m_y - other.m_y); }
    float x() const { return m_x; }
    float y() const { return m_y; }
    float operator*(const CGTileVector &other) const { return m_x * other.m_x + m_y * other.m_y; }

    float m_x;
    float m_y;
};

struct CGTileBounds {
    CGTileBounds();
    void extendTo(const CGTileVector &point) __asm__("FUN_080cd5ec");

    CGTileVector m_first;
    CGTileVector m_last;
};

class CGOpenGLState {
public:
    void addTexture(unsigned texture) __asm__("FUN_08cf64c4");
    void addTextureImage(int level, int format, int width, int height, int border, int type) __asm__("FUN_08cf8be8");
};

class CGOpenGLSurface {
public:
    CGTilePoint m_size;
    int m_lock;
};
class CGOpenGLContext;
class CGGRTransform;

class CGTileContentRenderer {
public:
    virtual void render(const CGGRTransform &transform, const CGTileArea &area,
                        CGOpenGLSurface *surface, float zoom, float scale, const int &isCancelled, void *styles, int markers,
                        int tileKind, int isForced) = 0;
};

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
    virtual void init() __asm__("FUN_0932503c");
    virtual void setTileSize(const CGTileSize &size) __asm__("FUN_093232cc");
    virtual CGTileArea viewArea() const __asm__("FUN_09323a30");
    virtual void invalidate() __asm__("FUN_09323f20");
    virtual int update(CGTileContentRenderer *contentRenderer, const CGTileVector *corners, const CGTileVector *prefetchCorners,
                       const CGTilePoint &position, const CGTilePoint &direction, const int &isCancelled, int limit, float zoom,
                       float scale, void *styles, int markers, int tileKind, int isForced) __asm__("FUN_09325128");
    virtual void renderTiles(const CGTileIndexList &indices, const int &isCancelled, int limit, float zoom, float scale, void *styles,
                             int isPrefetched, int markers, int tileKind, int isForced) __asm__("FUN_09325c40");
    int getBorderSize() const __asm__("FUN_093234e8");
    void copyTexImage(unsigned texture, int x, int y, int width, int height) const __asm__("FUN_09323560");
    static int floorDivide(int value, int size) __asm__("FUN_093239a8");
    static int floorModulo(int value, int size) { return value - floorDivide(value, size) * size; }
    CGTilePoint tileAt(const CGTilePoint &point) const __asm__("FUN_093239d8");
    CGTileSize tileSize() const __asm__("FUN_09323a54");
    int tileIndex(const CGTilePoint &tile) const __asm__("FUN_09323a6c");
    void begin(const CGTileArea &viewport) __asm__("FUN_093233e8");
    void setView(const CGTileVector *corners, const CGTileVector *borders) __asm__("FUN_09324ca0");
    void update(const CGTileArea &area) __asm__("FUN_09324304");
    const CGTextureTile &getTexTile(const CGTilePoint &tile) const __asm__("FUN_093244f0");
    int getFreeBufferTexture(int mayReset) __asm__("FUN_09323f94");
    int isVisible(const CGTilePoint &corner, const CGTileVector *corners, const CGTileVector *normals,
                  float radius) const __asm__("FUN_09323314");
    int findTile(const CGTilePoint &tile) const __asm__("FUN_093242d0");
    void releaseTextures() __asm__("FUN_09323cc8");
    void recreateTextures() __asm__("FUN_0932425c");
    void releasePendingTextures() __asm__("FUN_09323d44");
    int findFreeTile() const __asm__("FUN_09323e54");
    void resetTile(int index) __asm__("FUN_09323eb4");

private:
    void deleteBufferTextures() __asm__("FUN_09323c28");
    void createBufferTextures() __asm__("FUN_0932407c");
    void renderArea(const CGTileIndexList &indices, CGTileArea &area, const CGTileVector &pixels, const int &isCancelled,
                    float zoom, float scale, void *styles, int isPrefetched, int markers, int tileKind, int isForced) __asm__("FUN_0932464c");

    CGOpenGLContext *m_context;
    CGTileContentRenderer *m_contentRenderer;
    CGOpenGLSurface *m_surface;
    int m_textureSize;
    CGTileSize m_tileSize;
    CGTileArea m_viewArea;
    CGTextureTileList m_tiles;
    int m_nextTile;
    int m_maxTiles;
    int m_gridSize;
    CGTilePoint m_gridOrigin;
    CGTilePoint m_firstTile;
    CGTileIndexList m_grid;
    int m_borderBits;
    unsigned m_borderTexture;
    int m_state;
    int m_isStarted;
    int m_isInitialized;
};

#endif
