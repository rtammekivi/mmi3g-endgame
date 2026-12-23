/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char texturedFaceFile[] __asm__("s_09a02390");
extern const int textureHeight __asm__("d_09a02838");
extern const int textureWidth __asm__("d_09a0283c");

struct SGFacePosition {
    float m_x;
    float m_y;
    float m_z;
};

struct SGFaceColor {
    float m_values[4];
};

struct SGFaceVertex {
    void set(const SGFacePosition &position, float textureX, float textureY, const SGFaceColor &color)
    {
        m_position[0] = position.m_x;
        m_position[1] = position.m_y;
        m_position[2] = position.m_z;
        m_texture[0] = textureX;
        m_texture[1] = textureY;
        m_color[0] = color.m_values[0];
        m_color[1] = color.m_values[1];
        m_color[2] = color.m_values[2];
        m_color[3] = color.m_values[3];
    }

    float m_position[3];
    float m_texture[2];
    float m_color[4];
};

struct SGTextureArea {
    SGTextureArea(float left, float right, float top, float bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

class CGFaceTexture {
public:
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

void setFaceVertices(SGFaceVertex *vertices, const CGFaceTexture &texture, const SGFacePosition &bottomLeft, const SGFacePosition &bottomRight,
                     const SGFacePosition &topRight, const SGFacePosition &topLeft, const SGFaceColor &color, int isTriangles) __asm__("FUN_092ada70");

void setFaceVertices(SGFaceVertex *vertices, const CGFaceTexture &texture, const SGFacePosition &bottomLeft, const SGFacePosition &bottomRight,
                     const SGFacePosition &topRight, const SGFacePosition &topLeft, const SGFaceColor &color, int isTriangles)
{
    if (!vertices) {
        hbAssertFailed(807, texturedFaceFile);
        return;
    }
    SGTextureArea area((texture.m_x + 0.5f) / textureWidth, (texture.m_x + texture.m_width - 0.5f) / textureWidth,
                       (texture.m_y + 0.5f) / textureHeight, (texture.m_y + texture.m_height - 0.5f) / textureHeight);
    vertices->set(bottomLeft, area.m_left, area.m_bottom, color);
    vertices++;
    vertices->set(bottomRight, area.m_right, area.m_bottom, color);
    vertices++;
    vertices->set(topRight, area.m_right, area.m_top, color);
    vertices++;
    vertices->set(topLeft, area.m_left, area.m_top, color);
    if (isTriangles) {
        vertices++;
        vertices->set(bottomLeft, area.m_left, area.m_bottom, color);
        vertices++;
        vertices->set(topRight, area.m_right, area.m_top, color);
    }
}
