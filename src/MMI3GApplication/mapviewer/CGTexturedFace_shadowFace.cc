/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct SGFaceVertex {
    float m_position[3];
    float m_texture[2];
    float m_color[4];
};

struct SGFacePosition {
    SGFacePosition() {}
    SGFacePosition(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}

    float m_x;
    float m_y;
    float m_z;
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

class CGFaceTexture {
public:
    unsigned short width() const { return m_width; }
    unsigned short height() const { return m_height; }

private:
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

void setFaceVertices(SGFaceVertex *vertices, const CGFaceTexture &texture, const SGFacePosition &bottomLeft, const SGFacePosition &bottomRight,
                     const SGFacePosition &topRight, const SGFacePosition &topLeft, const SGFaceColor &color, int isTriangles) __asm__("FUN_092ada70");

class CGTexturedFace {
public:
    SGFaceVertex *addFace() __asm__("FUN_092ada18");
    void addShadowFace(float height, float x, float y, float alpha, const CGFaceTexture &texture, const SGFacePosition &position)
        __asm__("FUN_092adc9c");

private:
    int m_0[2];
    float m_scale;
    int m_12[10];
    float m_directionX;
    float m_directionY;
    int m_60[68];
    int m_verticesPerFace;
};

void CGTexturedFace::addShadowFace(float height, float x, float y, float alpha, const CGFaceTexture &texture, const SGFacePosition &position)
{
    float offsetX = x * m_scale;
    float offsetY = y * m_scale;
    float left = position.m_x + offsetX * m_directionX - offsetY * m_directionY;
    float bottom = position.m_y + offsetX * m_directionY + offsetY * m_directionX;
    float top = position.m_z + height * m_scale;
    float width = texture.width() * m_scale;
    float length = texture.height() * m_scale;
    float widthX = width * m_directionX;
    float widthY = width * m_directionY;
    float lengthX = -length * m_directionY;
    float lengthY = length * m_directionX;
    SGFacePosition bottomLeft(left, bottom, top);
    SGFacePosition bottomRight(left + widthX, bottom + widthY, top);
    SGFacePosition topRight(left + widthX + lengthX, bottom + widthY + lengthY, top);
    SGFacePosition topLeft(left + lengthX, bottom + lengthY, top);
    SGFaceColor color(1, 1, 1, alpha);
    SGFaceVertex *vertices = addFace();
    if (!vertices)
        return;
    setFaceVertices(vertices, texture, bottomLeft, bottomRight, topRight, topLeft, color, m_verticesPerFace == 6);
}
