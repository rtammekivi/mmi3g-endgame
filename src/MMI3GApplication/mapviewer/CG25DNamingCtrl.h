#ifndef CG25DNAMINGCTRL_H
#define CG25DNAMINGCTRL_H

#pragma interface

int roundToInt(double value) __asm__("FUN_09259a98");
int lockMutex(int *mutex) __asm__("FUN_0804c770");
int unlockMutex(int *mutex) __asm__("FUN_0804bd28");

struct CGNamingVector {
    CGNamingVector(double x, double y) : m_x(x), m_y(y) {}

    double m_x;
    double m_y;
};

struct CGNamingPoint {
    CGNamingPoint(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct CGNamingExtent {
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CGNamingRect {
    CGNamingRect();
    CGNamingRect(const CGNamingRect &other);
    CGNamingRect &operator=(const CGNamingRect &other) __asm__("FUN_080bbd40");
    CGNamingRect unite(const CGNamingRect &other) const __asm__("FUN_08d526e0");
    int operator!=(const CGNamingRect &other) const __asm__("FUN_080bc200");
    void normalize() __asm__("FUN_080bc260");
    CGNamingRect &moveBy(const CGNamingPoint &offset) __asm__("FUN_08d563fc");
    const CGNamingExtent &size() const { return m_size; }
    int x() const { return m_x; }
    int y() const { return m_y; }
    int intersects(const CGNamingRect &other) const
    {
        return m_x < other.x() + other.size().m_width && m_x + size().m_width > other.m_x
            && m_y < other.m_y + other.size().m_height && m_y + size().m_height > other.m_y;
    }
    void setWidth(int width)
    {
        m_size.m_width = width;
        normalize();
    }
    void setHeight(int height)
    {
        m_size.m_height = height;
        normalize();
    }

    int m_x;
    int m_y;
    CGNamingExtent m_size;
};

struct CGNamingTransform {
    CGNamingTransform();
    void apply(CGNamingVector &point) const __asm__("FUN_08d5999c");
    CGNamingTransform &operator=(const CGNamingTransform &other)
    {
        m_scaleX = other.m_scaleX;
        m_skewX = other.m_skewX;
        m_skewY = other.m_skewY;
        m_scaleY = other.m_scaleY;
        m_offsetX = other.m_offsetX;
        m_offsetY = other.m_offsetY;
        return *this;
    }

    double m_scaleX;
    double m_skewX;
    double m_skewY;
    double m_scaleY;
    double m_offsetX;
    double m_offsetY;
};

struct CGNamingPosition {
    CGNamingPosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    CGNamingPosition operator*(float factor) const __asm__("FUN_093c7548");

    float m_x;
    float m_y;
    float m_z;
};

struct CGNamingMatrix {
    CGNamingMatrix();
    CGNamingPosition operator*(const CGNamingPosition &position) const __asm__("FUN_093c69d4");
    const float &at(int row, int column) const { return m_values[4 * row + column]; }
    CGNamingMatrix &operator=(const CGNamingMatrix &other) __asm__("FUN_093c63da");

    float m_values[16];
};

struct CGNamingSize {
    CGNamingSize(int width, int height) : m_width(width), m_height(height) {}
    CGNamingSize &operator=(const CGNamingSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

class CGNamingCamera {
public:
    CGNamingCamera() : m_size(0, 0) {}
    virtual void project(CGNamingVector &point) const;
    virtual void project(CGNamingPoint &point) const;
    virtual void projectPosition(CGNamingPoint &point) const;
    virtual ~CGNamingCamera();
    const CGNamingTransform &transform() const { return m_transform; }
    void setTransform(const CGNamingTransform &transform) { m_transform = transform; }
    void setMatrix(const CGNamingMatrix &matrix) { m_matrix = matrix; }
    void setSize(const CGNamingSize &size) { m_size = size; }

protected:
    CGNamingTransform m_transform;
    CGNamingMatrix m_matrix;
    CGNamingSize m_size;
};

class CGNamingPerspectiveCamera : public CGNamingCamera {
public:
    void projectVector(CGNamingVector &point) const __asm__("FUN_09326998");
    void projectPoint(CGNamingPoint &point) const __asm__("FUN_09326b60");
    void projectPosition(CGNamingPoint &point) const __asm__("FUN_09326ac4");
};

class CGNamingFlatCamera : public CGNamingCamera {
public:
    void projectPoint(CGNamingPoint &point) const __asm__("FUN_09326be4");
    void projectPosition(CGNamingPoint &point) const __asm__("FUN_09326c44");
};

struct CGNamingContext;

struct CGNamingOutput {
    int m_0[3];
    CGNamingContext *m_context;
};

class CGNamingManager {
public:
    void setModes(const int *modes) __asm__("FUN_09286b90");
    void setContext(CGNamingContext *context) { m_output.m_context = context; }
    void setEnabled(int isEnabled) __asm__("FUN_09286cb8");

private:
    char m_0[1532];
    CGNamingOutput m_output;
    char m_1548[96];
};

struct CGNamingTileContent {
    CGNamingTileContent();
    ~CGNamingTileContent();
    CGNamingTileContent &operator=(const CGNamingTileContent &other) __asm__("FUN_0925a66c");

    void *m_content;
};

struct CGNamingTile {
    CGNamingTile();
    CGNamingTile &operator=(const CGNamingTile &other)
    {
        m_isValid = other.m_isValid;
        m_key = other.m_key;
        m_context = other.m_context;
        m_content = other.m_content;
        m_area = other.m_area;
        m_36[0] = other.m_36[0];
        m_36[1] = other.m_36[1];
        m_36[2] = other.m_36[2];
        m_36[3] = other.m_36[3];
        m_36[4] = other.m_36[4];
        m_36[5] = other.m_36[5];
        m_isVisible = other.m_isVisible;
        m_64 = other.m_64;
        return *this;
    }

    int m_isValid;
    unsigned long long m_key __attribute__((packed, aligned(4)));
    int m_context;
    CGNamingTileContent m_content;
    CGNamingRect m_area;
    int m_36[6];
    int m_isVisible;
    int m_64;
};

struct CGNamingTileSource {
    const CGNamingTile &tile() const { return m_tile; }

    char m_0[252];
    CGNamingTile m_tile;
};

struct CGNamingLock {
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");
};

struct CGNamingContext {
    int m_0[2];
    CGNamingLock m_lock;
};

class CGNamingDisplay {
public:
    void activate(CGNamingContext *context) __asm__("FUN_08d08be4");
    void deactivate() __asm__("FUN_08d07e38");
};

class CGNamingView;
class CGNamingTarget;

class CGNamingRenderer {
public:
    void startNaming(const CGNamingTarget &target, const CGNamingView &view, CGNamingTile *tiles, int count,
        int state, int style, int language, int flags, int height, int width, int isComplete, const CGNamingTransform &transform) __asm__("FUN_092a0534");
    int doNamingStep() __asm__("FUN_092a06a0");
    void setModes(const int *modes)
    {
        lockMutex(&m_mutex);
        m_manager.setModes(modes);
        unlockMutex(&m_mutex);
    }
    void setContext(CGNamingContext *context)
    {
        lockMutex(&m_mutex);
        m_manager.setContext(context);
        unlockMutex(&m_mutex);
    }
    void finishNaming() { unlockMutex(&m_mutex); }
    void disableNaming()
    {
        lockMutex(&m_mutex);
        m_manager.setEnabled(0);
        unlockMutex(&m_mutex);
    }

private:
    char m_0[34384];
    CGNamingManager m_manager;
    int m_mutex;
};

class CG25DNamingCtrl {
public:
    void init(CGNamingRenderer *renderer, CGNamingContext &context) __asm__("FUN_0932710c");
    void resetArea() __asm__("FUN_09326810");
    void setCamera(const CGNamingTransform &transform, const CGNamingMatrix &matrix, const CGNamingSize &size) __asm__("FUN_093268d0");
    void cancel() __asm__("FUN_09326840");
    void doNaming(CGNamingDisplay *display, const CGNamingView &view, const CGNamingTarget &target,
        CGNamingTileSource **sources, int count, int width, int height, int style, int language) __asm__("FUN_09326e04");
    void extendTo(const CGNamingRect &area) __asm__("FUN_09327260");

private:
    CGNamingRect area() const { return m_area; }

    CGNamingRenderer *m_renderer;
    CGNamingCamera *m_camera;
    CGNamingContext *m_context;
    int m_isPerspective;
    int m_flags;
    int m_isChanged;
    int m_state;
    int m_isMoved;
    CGNamingRect m_area;
};

#endif
