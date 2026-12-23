/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 sqrtf=0x0804b0b0 _ZN13CGMapIntervalC1Ev=0x093c5544 _ZN14CGTexturedFaceC1Eifffffjjf=0x092ac270 _ZN14CGTexturedFaceC1EifffffffjjS0_=0x092ac304 */
extern "C" float sqrtf(float value);

extern float depthScale __asm__("d_09a5f314");
extern float depthOffset __asm__("d_09a5f310");
extern float limitScale __asm__("d_09a5f30c");
extern float limitOffset __asm__("d_09a5f308");

void setScaleRange(float from, float to, float minimum, float maximum) __asm__("FUN_092ac218");

void setScaleRange(float from, float to, float minimum, float maximum)
{
    depthScale = 1 / (from - to);
    depthOffset = -depthScale * to;
    limitScale = 1 / (minimum - maximum);
    limitOffset = -limitScale * maximum;
}

class CGMapInterval {
public:
    CGMapInterval();

private:
    int m_from;
    int m_to;
};

struct SGFacePoint {
    float m_x;
    float m_y;
};

struct SGFaceCorners {
    float m_texture[8];
    float m_position[8];
};

class CGFaceTexture {
public:
    void coordinates(SGFaceCorners *corners) const __asm__("FUN_092afb08");
    unsigned short width() const { return m_width; }
    unsigned short height() const { return m_height; }

private:
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

class CGTexturedFace {
public:
    CGTexturedFace(int texture, float scale, float x, float y, float width, float height, float priority, int mode, int layer);
    CGTexturedFace(int texture, float scale, float x, float y, float width, float height, float priority, float directionX, float directionY, int mode, int layer);
    void setCorners(SGFaceCorners *corners, int unused, const CGFaceTexture &texture, float x, float y) __asm__("FUN_092ac40c");
    void setDepth(float depth) __asm__("FUN_092acf60");

    int m_texture;
    int m_4;
    int m_8;
    int m_12;
    float m_scale;
    float m_x;
    float m_y;
    float m_height;
    float m_32;
    float m_36;
    float m_depth;
    float m_alpha;
    float m_48;
    float m_directionX;
    float m_directionY;
    int m_60;
    int m_isDirected;
    int m_mode;
    CGMapInterval m_interval;
    CGMapInterval m_80;
    unsigned long long m_tile;
    unsigned short m_element;
    int m_layer;
};

void CGTexturedFace::setCorners(SGFaceCorners *corners, int unused, const CGFaceTexture &texture, float x, float y)
{
    if (corners) {
        texture.coordinates(corners);
        float right = x + texture.width() * m_scale;
        float bottom = y + texture.height() * m_scale;
        float *position = corners->m_position;
        *position++ = x;
        *position++ = bottom;
        *position++ = x;
        *position++ = y;
        *position++ = right;
        *position++ = bottom;
        *position++ = right;
        *position = y;
    }
}

void CGTexturedFace::setDepth(float depth)
{
    m_depth = depth;
    m_alpha = depthScale * depth + depthOffset;
    float limit = limitScale * depth + limitOffset;
    if (m_alpha > limit)
        m_alpha = limit;
    if (m_alpha > 1)
        m_alpha = 1;
}

int compareFaces(const SGFacePoint &direction, const CGTexturedFace *a, const CGTexturedFace *b) __asm__("FUN_092ad0a4");

static inline float faceOrder(float x, float y, const CGTexturedFace *face)
{
    if (face->m_layer == -1)
        return x * face->m_x + y * face->m_y;
    return -(float)face->m_layer;
}

static inline int orderDepths(float first, float second)
{
    if (first < second)
        return 1;
    if (first > second)
        return -1;
    return 0;
}

int compareFaces(const SGFacePoint &direction, const CGTexturedFace *a, const CGTexturedFace *b)
{
    int result = 0;
    if (((a != 0) & (b != 0)) != 0) {
        float first = faceOrder(direction.m_x, direction.m_y, a);
        float second = faceOrder(direction.m_x, direction.m_y, b);
        result = orderDepths(first, second);
    }
    return result;
}

CGTexturedFace::CGTexturedFace(int texture, float scale, float x, float y, float width, float height, float priority, int mode, int layer)
    : m_texture(texture), m_4(0), m_8(0), m_12(0), m_scale(scale), m_x(x), m_y(y), m_height(0), m_32(width), m_36(height), m_depth(0), m_alpha(1),
      m_48(priority), m_directionX(0), m_directionY(0), m_60(0), m_isDirected(0), m_mode(mode), m_tile(0), m_element(0), m_layer(layer)
{
}

CGTexturedFace::CGTexturedFace(int texture, float scale, float x, float y, float width, float height, float priority, float directionX,
                               float directionY, int mode, int layer)
    : m_texture(texture), m_4(0), m_8(0), m_12(0), m_scale(scale), m_x(x), m_y(y), m_height(0), m_32(width), m_36(height), m_depth(0), m_alpha(1),
      m_48(priority), m_directionX(directionX), m_directionY(directionY), m_60(0), m_isDirected(1), m_mode(mode), m_tile(0), m_element(0), m_layer(layer)
{
    if (m_isDirected) {
        float scale = 1 / sqrtf(m_directionX * m_directionX + m_directionY * m_directionY);
        if (m_directionY < 0)
            scale = -scale;
        m_directionY *= scale;
        m_directionX *= scale;
    }
}
