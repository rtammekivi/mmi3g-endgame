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
    int m_width;
    int m_height;
};

struct CGNamingRect {
    CGNamingRect(const CGNamingRect &other);
    CGNamingRect &operator=(const CGNamingRect &other) __asm__("FUN_080bbd40");
    CGNamingRect unite(const CGNamingRect &other) const __asm__("FUN_08d526e0");
    int operator!=(const CGNamingRect &other) const __asm__("FUN_080bc200");
    void normalize() __asm__("FUN_080bc260");
    CGNamingRect &moveBy(const CGNamingPoint &offset) __asm__("FUN_08d563fc");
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
    CGNamingPosition operator*(const CGNamingPosition &position) const __asm__("FUN_093c69d4");
    const float &at(int row, int column) const { return m_values[4 * row + column]; }
    CGNamingMatrix &operator=(const CGNamingMatrix &other) __asm__("FUN_093c63da");

    float m_values[16];
};

struct CGNamingSize {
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
    virtual void project(CGNamingVector &point) const = 0;
    virtual void project(CGNamingPoint &point) const = 0;
    virtual void projectPosition(CGNamingPoint &point) const = 0;
    virtual ~CGNamingCamera();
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

struct CGNamingProgress {
    int m_0[3];
    int m_step;
};

class CGNamingManager {
public:
    void setEnabled(int isEnabled) __asm__("FUN_09286cb8");
    void resetStep() { m_progress.m_step = 0; }

private:
    char m_0[1532];
    CGNamingProgress m_progress;
    char m_1548[96];
};

class CGNamingRenderer {
public:
    void disableNaming()
    {
        lockMutex(&m_mutex);
        m_manager.setEnabled(0);
        unlockMutex(&m_mutex);
    }
    void resetNaming()
    {
        lockMutex(&m_mutex);
        m_manager.resetStep();
        unlockMutex(&m_mutex);
    }

private:
    char m_0[34384];
    CGNamingManager m_manager;
    int m_mutex;
};

class CG25DNamingCtrl {
public:
    void setCamera(const CGNamingTransform &transform, const CGNamingMatrix &matrix, const CGNamingSize &size) __asm__("FUN_093268d0");
    void cancel() __asm__("FUN_09326840");
    void extendTo(const CGNamingRect &area) __asm__("FUN_09327260");

private:
    CGNamingRenderer *m_renderer;
    CGNamingCamera *m_camera;
    void *m_context;
    int m_isPerspective;
    int m_flags;
    int m_isChanged;
    int m_state;
    int m_isMoved;
    CGNamingRect m_area;
};

#endif
