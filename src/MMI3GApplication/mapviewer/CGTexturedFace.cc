/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-if-conversion -fno-if-conversion2 -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: glVertexPointer=0x0804b5b8 glTexCoordPointer=0x08048c44 glColorPointer=0x0804c8c0 glDrawArrays=0x08049e50 glMatrixMode=0x0804a0d4 glPushMatrix=0x0804c0a8 glLoadIdentity=0x0804b3f8 glTranslatef=0x0804cd58 glPopMatrix=0x0804b564 __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c glBindTexture=0x0804c1a4 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char texturedFaceFile[] __asm__("s_09a02390");

extern "C" {
void glBindTexture(unsigned target, unsigned texture);
void glVertexPointer(int size, unsigned type, int stride, const void *data);
void glTexCoordPointer(int size, unsigned type, int stride, const void *data);
void glColorPointer(int size, unsigned type, int stride, const void *data);
void glDrawArrays(unsigned mode, int first, int count);
void glMatrixMode(unsigned mode);
void glPushMatrix();
void glPopMatrix();
void glLoadIdentity();
void glTranslatef(float x, float y, float z);
}

void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

struct SGFaceVertex {
    float m_position[3];
    float m_texture[2];
    float m_color[4];
};

struct SGFaceBuffer {
    unsigned m_capacity;
    unsigned m_count;
    SGFaceVertex *m_vertices;
};

struct SGFaceArea {
    float left() const { return m_x; }
    float top() const { return m_y; }
    float right() const { return m_x + m_width; }
    float bottom() const { return m_y + m_height; }

    float m_x;
    float m_y;
    float m_width;
    float m_height;
};

typedef void (*FaceDrawFunction)(const SGFaceVertex *vertices, unsigned count);

class CGTexturedFace {
public:
    void allocateScreenFaces(unsigned count) __asm__("FUN_092ad3dc");
    void allocateFaces(unsigned count) __asm__("FUN_092ad45c");
    SGFaceVertex *addScreenFace() __asm__("FUN_092ad9c0");
    SGFaceVertex *addFace() __asm__("FUN_092ada18");
    void drawScreenFaces(float depth) __asm__("FUN_092addc8");
    void drawFaces() __asm__("FUN_092adebc");

private:
    int m_0;
    unsigned m_texture;
    int m_8[55];
    SGFaceBuffer m_screenFaces;
    SGFaceBuffer m_faces;
    int m_252[16];
    SGFaceArea m_area;
    unsigned m_verticesPerFace;
    FaceDrawFunction m_draw;
};

void drawFaceTriangles(const SGFaceVertex *vertices, unsigned count) __asm__("FUN_092ae724");
void drawFaceQuads(const SGFaceVertex *vertices, unsigned count) __asm__("FUN_092ae7b4");

void CGTexturedFace::allocateScreenFaces(unsigned count)
{
    if (count != m_screenFaces.m_capacity) {
        if (m_screenFaces.m_vertices) {
            delete[] m_screenFaces.m_vertices;
            m_screenFaces.m_vertices = 0;
        }
        m_screenFaces.m_capacity = 0;
        m_screenFaces.m_count = 0;
        if (count) {
            m_screenFaces.m_vertices = new SGFaceVertex[count * m_verticesPerFace];
            m_screenFaces.m_capacity = count;
        }
    }
}

void CGTexturedFace::allocateFaces(unsigned count)
{
    if (count != m_faces.m_capacity) {
        if (m_faces.m_vertices) {
            delete[] m_faces.m_vertices;
            m_faces.m_vertices = 0;
        }
        m_faces.m_capacity = 0;
        m_faces.m_count = 0;
        if (count) {
            m_faces.m_vertices = new SGFaceVertex[count * m_verticesPerFace];
            m_faces.m_capacity = count;
        }
    }
}

SGFaceVertex *CGTexturedFace::addScreenFace()
{
    if (m_screenFaces.m_capacity > m_screenFaces.m_count) {
        if (!m_screenFaces.m_vertices) {
            hbAssertFailed(776, texturedFaceFile);
            return 0;
        }
        m_screenFaces.m_count++;
        return m_screenFaces.m_vertices + (m_screenFaces.m_count - 1) * m_verticesPerFace;
    }
    return 0;
}

SGFaceVertex *CGTexturedFace::addFace()
{
    if (m_faces.m_capacity > m_faces.m_count) {
        if (!m_faces.m_vertices) {
            hbAssertFailed(788, texturedFaceFile);
            return 0;
        }
        m_faces.m_count++;
        return m_faces.m_vertices + (m_faces.m_count - 1) * m_verticesPerFace;
    }
    return 0;
}

void CGTexturedFace::drawScreenFaces(float depth)
{
    glMatrixMode(5888);
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(5889);
    glPushMatrix();
    glLoadIdentity();
    setOrthogonalProjection(m_area.left(), m_area.right(), m_area.top(), m_area.bottom(), 1, -1);
    glTranslatef(0, 0, depth);
    if (m_texture)
        glBindTexture(3553, m_texture);
    m_draw(m_screenFaces.m_vertices, m_screenFaces.m_count);
    glBindTexture(3553, 0);
    glMatrixMode(5889);
    glPopMatrix();
    glMatrixMode(5888);
    glPopMatrix();
}

void CGTexturedFace::drawFaces()
{
    if (m_texture)
        glBindTexture(3553, m_texture);
    m_draw(m_faces.m_vertices, m_faces.m_count);
    glBindTexture(3553, 0);
}

void drawFaceTriangles(const SGFaceVertex *vertices, unsigned count)
{
    if (count) {
        if (!vertices) {
            hbAssertFailed(1312, texturedFaceFile);
            return;
        }
        glVertexPointer(3, 5126, sizeof(SGFaceVertex), vertices->m_position);
        glTexCoordPointer(2, 5126, sizeof(SGFaceVertex), vertices->m_texture);
        glColorPointer(4, 5126, sizeof(SGFaceVertex), vertices->m_color);
        glDrawArrays(4, 0, count * 6);
    }
}

void drawFaceQuads(const SGFaceVertex *vertices, unsigned count)
{
    if (count) {
        if (!vertices) {
            hbAssertFailed(1329, texturedFaceFile);
            return;
        }
        glVertexPointer(3, 5126, sizeof(SGFaceVertex), vertices->m_position);
        glTexCoordPointer(2, 5126, sizeof(SGFaceVertex), vertices->m_texture);
        glColorPointer(4, 5126, sizeof(SGFaceVertex), vertices->m_color);
        glDrawArrays(7, 0, count * 4);
    }
}
