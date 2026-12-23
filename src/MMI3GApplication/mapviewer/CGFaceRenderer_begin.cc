/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 _FSin=0x0804a10c memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN12CGDrawMatrixC1Ev=0x093c6644 */
extern "C" float _FSin(float angle, unsigned quadrant);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char texturedFaceFile[] __asm__("s_09a02390");

struct SGFacePosition {
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    void normalize() __asm__("FUN_093c75f8");
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }
    float operator[](int index) const { return (&m_x)[index]; }

    float m_x;
    float m_y;
    float m_z;
};

struct SGFaceCenter {
    SGFaceCenter &operator=(const SGFaceCenter &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

class CGFaceVector {
public:
    CGFaceVector(float x, float y, float z, float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    CGFaceVector &operator=(const CGFaceVector &other)
    {
        if (&other != this)
            for (int i = 0; i < 4; i++)
                m_values[i] = other[i];
        return *this;
    }
    float operator[](unsigned index) const
    {
        if (index > 3)
            hbAssertFailed(331, texturedFaceFile);
        return m_values[index];
    }

    float &operator[](unsigned index)
    {
        if (index > 3)
            hbAssertFailed(320, texturedFaceFile);
        return m_values[index];
    }
    void set(int index, float value) { m_values[index] = value; }

    float m_values[4];
};

class CGDrawMatrix {
public:
    CGDrawMatrix();
    CGDrawMatrix(const CGDrawMatrix &other);
    CGDrawMatrix &operator=(const CGDrawMatrix &other) __asm__("FUN_093c63da");
    CGDrawMatrix operator*(const CGDrawMatrix &other) const __asm__("FUN_093c6660");
    void set(unsigned row, unsigned column, float value) __asm__("FUN_093c640c");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    void setRotationZ(float angle) __asm__("FUN_093c6534");

private:
    float m_values[4][4];
};

static inline CGDrawMatrix rotationX(float angle)
{
    CGDrawMatrix rotation;
    rotation.setRotationX(angle);
    return rotation;
}

static inline CGDrawMatrix rotationZ(float angle)
{
    CGDrawMatrix rotation;
    rotation.setRotationZ(angle);
    return rotation;
}

struct SGFaceBuffer {
    unsigned m_capacity;
    unsigned m_count;
    void *m_vertices;
};

class CGFaceRenderer {
public:
    void begin(void *context, float scale, float yaw, float pitch, const SGFacePosition &eye, const SGFaceCenter &center, float radius,
               const SGFacePosition &light, unsigned screenFaceCount, unsigned faceCount, float depth) __asm__("FUN_092ad4c4");
    void allocateScreenFaces(unsigned count) __asm__("FUN_092ad3dc");
    void allocateFaces(unsigned count) __asm__("FUN_092ad45c");

private:
    void *m_context;
    int m_boundTexture;
    float m_pixelScale;
    float m_yaw;
    float m_pitch;
    SGFacePosition m_eye;
    SGFaceCenter m_center;
    float m_radius;
    CGFaceVector m_direction;
    CGDrawMatrix m_view;
    CGDrawMatrix m_shadowView;
    int m_196[3];
    CGFaceVector m_light;
    float m_referenceDepth;
    SGFaceBuffer m_screenFaces;
    SGFaceBuffer m_faces;
};

void CGFaceRenderer::begin(void *context, float scale, float yaw, float pitch, const SGFacePosition &eye, const SGFaceCenter &center, float radius,
                           const SGFacePosition &light, unsigned screenFaceCount, unsigned faceCount, float depth)
{
    m_pixelScale = scale;
    m_yaw = yaw;
    m_pitch = pitch;
    m_eye = eye;
    m_center = center;
    m_radius = radius;
    m_referenceDepth = depth;
    m_direction = CGFaceVector(_FSin(m_yaw / 57.295776f, 1), _FSin(m_yaw / 57.295776f, 0), _FSin(m_pitch / 57.295776f, 1), _FSin(m_pitch / 57.295776f, 0));
    m_view = rotationZ(m_yaw / 57.29577951308232);
    m_view = m_view * rotationX(m_pitch / 57.29577951308232);
    SGFacePosition direction(light[0], light[1], light[2]);
    direction.normalize();
    m_light[0] = direction.x() * m_direction.m_values[0] - direction.y() * m_direction.m_values[1];
    m_light[1] = direction.x() * m_direction.m_values[1] + direction.y() * m_direction.m_values[0];
    m_light.set(2, direction.z());
    m_light.set(3, 0);
    float plane[4] = {0, 0, 1, 0};
    float dot = plane[0] * m_light[0] + plane[1] * m_light[1] + plane[2] * m_light[2] + plane[3] * m_light[3];
    m_shadowView.set(0, 0, dot - m_light[0] * plane[0]);
    m_shadowView.set(0, 1, 0.0f - m_light[0] * plane[1]);
    m_shadowView.set(0, 2, 0.0f - m_light[0] * plane[2]);
    m_shadowView.set(0, 3, 0.0f - m_light[0] * plane[3]);
    m_shadowView.set(1, 0, 0.0f - m_light[1] * plane[0]);
    m_shadowView.set(1, 1, dot - m_light[1] * plane[1]);
    m_shadowView.set(1, 2, 0.0f - m_light[1] * plane[2]);
    m_shadowView.set(1, 3, 0.0f - m_light[1] * plane[3]);
    m_shadowView.set(2, 0, 0.0f - m_light[2] * plane[0]);
    m_shadowView.set(2, 1, 0.0f - m_light[2] * plane[1]);
    m_shadowView.set(2, 2, dot - m_light[2] * plane[2]);
    m_shadowView.set(2, 3, 0.0f - m_light[2] * plane[3]);
    m_shadowView.set(3, 0, 0.0f - m_light[3] * plane[0]);
    m_shadowView.set(3, 1, 0.0f - m_light[3] * plane[1]);
    m_shadowView.set(3, 2, 0.0f - m_light[3] * plane[2]);
    m_shadowView.set(3, 3, dot - m_light[3] * plane[3]);
    m_shadowView = m_shadowView * m_view;
    if (screenFaceCount > m_screenFaces.m_capacity)
        allocateScreenFaces(screenFaceCount);
    m_screenFaces.m_count = 0;
    if (faceCount > m_faces.m_capacity)
        allocateFaces(faceCount);
    m_faces.m_count = 0;
    m_boundTexture = 0;
    m_context = context;
}
