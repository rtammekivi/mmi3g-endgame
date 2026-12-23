/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGMapDrawContextC1Ei=0x092ad128 _ZN12CGDrawMatrixC1Ev=0x093c6644 _ZN13CGDrawTextureC1Ei=0x092afae4 */
class CGDrawMatrix {
public:
    CGDrawMatrix();

private:
    float m_values[16];
};

class CGDrawTexture {
public:
    CGDrawTexture(int texture);

private:
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

struct SGDrawColor {
    SGDrawColor()
    {
        for (int i = 0; i < 4; i++)
            m_values[i] = 0;
    }

    float m_values[4];
};

struct SGDrawVertex;

typedef void (*DrawFunction)(const SGDrawVertex *vertices, unsigned count);

void drawTriangles(const SGDrawVertex *vertices, unsigned count) __asm__("FUN_092ae724");
void drawQuads(const SGDrawVertex *vertices, unsigned count) __asm__("FUN_092ae7b4");

class CGMapDrawContext {
public:
    CGMapDrawContext(int isWithoutQuads);

private:
    int m_0;
    int m_4;
    float m_8;
    float m_12;
    float m_16;
    float m_20;
    float m_24;
    float m_28;
    double m_32;
    double m_40;
    float m_48;
    SGDrawColor m_color;
    CGDrawMatrix m_model;
    CGDrawMatrix m_projection;
    CGDrawTexture m_texture;
    SGDrawColor m_textureColor;
    float m_224;
    unsigned m_screenCapacity;
    unsigned m_screenCount;
    SGDrawVertex *m_screenVertices;
    unsigned m_capacity;
    unsigned m_count;
    SGDrawVertex *m_vertices;
    CGDrawMatrix m_view;
    SGDrawColor m_area;
    unsigned m_verticesPerFace;
    DrawFunction m_draw;
};

CGMapDrawContext::CGMapDrawContext(int isWithoutQuads)
    : m_0(0), m_4(0), m_8(1), m_12(0), m_16(0), m_20(0), m_24(0), m_28(0), m_32(0), m_40(0), m_48(0), m_texture(0), 
      m_224(0), m_screenCapacity(0), m_screenCount(0), m_screenVertices(0), m_capacity(0), m_count(0), m_vertices(0), m_verticesPerFace(isWithoutQuads ? 4 : 6), m_draw(isWithoutQuads ? drawQuads : drawTriangles)
{
}
