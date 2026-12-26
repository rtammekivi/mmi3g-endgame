#ifndef CGFACERENDERER_H
#define CGFACERENDERER_H

struct SGFacePosition {
    SGFacePosition() {}
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    SGFacePosition operator-(const SGFacePosition &other) const __asm__("FUN_093c7390");
    SGFacePosition operator+(const SGFacePosition &other) const __asm__("FUN_093c746c");
    SGFacePosition operator*(float factor) const __asm__("FUN_093c7548");
    SGFacePosition operator-() const __asm__("FUN_093c7584");
    float operator*(const SGFacePosition &other) const __asm__("FUN_093c750c");
    SGFacePosition cross(const SGFacePosition &other) const __asm__("FUN_093c74b0");
    void normalize() __asm__("FUN_093c75f8");
    SGFacePosition &operator*=(float factor) __asm__("FUN_093c76ac");
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct SGFaceVector {
    SGFaceVector(float x, float y) : m_x(x), m_y(y) {}
    SGFaceVector(const SGFaceVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

struct SGFaceCenter {
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct SGWindowPosition {
    SGWindowPosition() {}
    SGWindowPosition(float x, float y, float z, float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    float x() const { return m_values[0]; }
    float y() const { return m_values[1]; }
    float z() const { return m_values[2]; }
    float w() const { return m_values[3]; }

    float m_values[4];
};

class CGFaceTexture {
public:
    int texture() const { return m_texture; }
    unsigned short width() const { return m_width; }
    unsigned short height() const { return m_height; }

private:
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

struct SGFaceCorners {
    float m_texture[8];
    float m_position[8];
};

struct SGFaceColor {
    SGFaceColor(float red, float green, float blue, float alpha)
    {
        m_values[0] = red;
        m_values[1] = green;
        m_values[2] = blue;
        m_values[3] = alpha;
    }

    float m_values[4];
};

struct SGFaceVertex;

void setFaceVertices(SGFaceVertex *vertices, const CGFaceTexture &texture, const SGFacePosition &bottomLeft, const SGFacePosition &bottomRight,
                     const SGFacePosition &topRight, const SGFacePosition &topLeft, const SGFaceColor &color, int isTriangles) __asm__("FUN_092ada70");

struct SGFaceArea {
    float left() const { return m_x; }
    float top() const { return m_y; }
    float right() const { return m_x + m_width; }
    float bottom() const { return m_y + m_height; }
    float width() const { return m_width; }
    float height() const { return m_height; }

    float m_x;
    float m_y;
    float m_width;
    float m_height;
};

struct SGFaceBounds {
    enum { Left, Right, Top, Bottom };

    SGFaceBounds(float left, float right, float top, float bottom)
    {
        m_edges[Left] = left;
        m_edges[Right] = right;
        m_edges[Top] = top;
        m_edges[Bottom] = bottom;
    }

    float m_edges[4];
};

struct SGHomogeneousPosition {
    SGHomogeneousPosition()
    {
        for (int i = 0; i < 4; i++)
            m_values[i] = 0;
    }
    SGHomogeneousPosition(float x, float y, float z)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = 1;
    }
    SGHomogeneousPosition &operator=(const SGHomogeneousPosition &other);
    float operator[](unsigned index) const;

    float m_values[4];
};

class CGFaceMatrix {
public:
    SGHomogeneousPosition operator*(const SGHomogeneousPosition &position) const __asm__("FUN_093c6b14");

private:
    float m_values[4][4];
};

class CGFaceRotation {
public:
    SGFacePosition operator*(const SGFacePosition &position) const __asm__("FUN_093c69d4");

private:
    float m_values[3][3];
};

class CGCornerPoints {
public:
    void resize(int count, const SGFacePosition &position) __asm__("FUN_092a707c");
    SGFacePosition &operator[](int index) __asm__("FUN_092a007c");
};

class CGTextureManager;

class CGFaceRenderer {
public:
    SGWindowPosition windowPosition(const SGFacePosition &position) const __asm__("FUN_092adefc");
    int project(CGCornerPoints &points, const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX, float anchorY) const
        __asm__("FUN_092aec24");
    void drawShadow(const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX, float anchorY, float alpha)
        __asm__("FUN_092ae0c8");
    void drawScreenFace(const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX, float anchorY, float alpha)
        __asm__("FUN_092ae3d4");
    void drawFace(const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX, float anchorY, float alpha)
        __asm__("FUN_092adc9c");
    SGFaceVertex *addScreenFace() __asm__("FUN_092ad9c0");
    void drawFaces() __asm__("FUN_092adebc");
    void drawScreenFaces(float depth) __asm__("FUN_092addc8");
    int selectTexture(const CGFaceTexture *texture) __asm__("FUN_092b0a10");

    const SGFaceArea &area() const { return m_area; }
    float yawPitchCosSin() const { return m_yawPitchCosSin; }
    const SGFacePosition &eye() const { return m_eye; }
    const SGFaceCenter &center() const { return m_center; }
    float radius() const { return m_radius; }
    float squareDistanceTo(const SGFacePosition &position) const
    {
        float x = position.x() - m_center.x();
        float y = position.y() - m_center.y();
        return x * x + y * y;
    }
    int isHidden(const SGFaceBounds &bounds, const SGWindowPosition &window) const
    {
        return window.m_values[3] < 0 || bounds.m_edges[SGFaceBounds::Left] > area().right()
            || bounds.m_edges[SGFaceBounds::Right] < area().left() || bounds.m_edges[SGFaceBounds::Top] < area().top()
            || bounds.m_edges[SGFaceBounds::Bottom] > area().bottom();
    }

    enum { VerticesPerTriangleFace = 6 };

    int m_0;
    int m_boundTexture;
    float m_pixelScale;
    int m_12[2];
    SGFacePosition m_eye;
    SGFaceCenter m_center;
    float m_radius;
    float m_directionX;
    float m_directionY;
    float m_yawPitchCosSin;
    float m_shadowSlope;
    int m_68[16];
    CGFaceRotation m_rotation;
    int m_168[7];
    CGFaceTexture m_shadow;
    int m_208[4];
    float m_referenceDepth;
    int m_228[6];
    CGFaceMatrix m_projection;
    SGFaceArea m_area;
    int m_verticesPerFace;
};

class CGTexturedFace {
public:
    CGTexturedFace() {}
    CGTexturedFace(int texture, float scale, float x, float y, float width, float height, int mode, float priority, int layer);
    ~CGTexturedFace();
    int project(CGCornerPoints &points, const CGFaceRenderer &renderer) const __asm__("FUN_092aefa8");
    void setDepth(float depth) __asm__("FUN_092acf60");
    void drawOn(CGFaceRenderer *renderer) const __asm__("FUN_092ae844");
    void draw(CGTextureManager *textures, float yaw, float pitch, int isShadow) __asm__("FUN_092accb0");
    void draw(CGFaceRenderer *renderer, float yaw, float pitch, const SGFacePosition &position, int isShadow) __asm__("FUN_092acaa8");
    void drawFading(CGFaceRenderer *renderer, float yaw, float pitch, const SGFacePosition &eye, const SGFaceCenter &center, float radius, int isShadow)
        __asm__("FUN_092acce4");
    void setCorners(SGFaceCorners *corners, CGFaceRenderer *renderer, const CGFaceTexture &texture, float x, float y) __asm__("FUN_092ac40c");
    void drawCorners(SGFaceCorners *corners, const CGFaceTexture *texture, const SGFacePosition &position, float yaw, float pitch, int isShadow, int isFlat)
        __asm__("FUN_092ac5ec");

    void shadowMatrix(float *matrix, const float *plane, const float *light) __asm__("FUN_092ac49c");

    float height() const { return m_height; }
    void setAnchor(float x, float y)
    {
        m_anchorX = x;
        m_anchorY = y;
    }
    void setPosition(float x, float y, float z)
    {
        m_position.m_x = x;
        m_position.m_y = y;
        m_position.m_z = z;
    }

    CGFaceTexture *m_texture;
    CGFaceTexture *m_background;
    int m_kind;
    int m_backgroundKind;
    float m_scale;
    SGFacePosition m_position;
    float m_anchorX;
    float m_anchorY;
    float m_distance;
    float m_alpha;
    float m_height;
    float m_directionX;
    float m_directionY;
    int m_isKept;
    int m_isDirected;
    int m_hasShadow;
    int m_72[8];
};

static inline float squareDistance(const SGFacePosition &position, const SGFaceCenter &center)
{
    float x = position.x() - center.x();
    float y = position.y() - center.y();
    return x * x + y * y;
}

#endif
