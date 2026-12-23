/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGGMemTracker.h"

extern "C" void glDeleteTextures(int amount, const unsigned *textures) __asm__("FUN_0804cbd0");

class CGGRTextureList {
public:
    int count() const { return m_count; }
    unsigned &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
};

class CGMapJVRenderer {
public:
    void releaseSurface(void *surface) __asm__("FUN_08d078dc");
};

class CGGlobeTextures {
public:
    void deleteTextures() __asm__("FUN_092e2804");
    void shutDown() __asm__("FUN_092e2aa4");

private:
    int m_0[112];
    CGMapJVRenderer *m_renderer;
    int m_452[724];
    CGGRTextureList m_textures;
    int m_3360[1075];
    unsigned m_shadowTexture;
    int m_7664[23];
    int m_surface;
};

extern CGGMemTracker memTracker __asm__("d_09d0b444");

class CGGMemScope {
public:
    CGGMemScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGGMemScope() { memTracker.popConsumer(); }
};

extern const char textGlobeTextures[] __asm__("s_09a09650");

void CGGlobeTextures::deleteTextures()
{
    memTracker.freeMglDeleteTextures(1, (const int *)&m_textures[0]);
    glDeleteTextures(1, &m_textures[0]);
    m_textures[0] = 0;
    for (int i = 1; i < m_textures.count(); i++) {
        memTracker.freeMglDeleteTextures(1, (const int *)&m_textures[i]);
        glDeleteTextures(1, &m_textures[i]);
        m_textures[i] = 0;
    }
    memTracker.freeMglDeleteTextures(1, (const int *)&m_shadowTexture);
    glDeleteTextures(1, &m_shadowTexture);
    m_shadowTexture = 0;
}

void CGGlobeTextures::shutDown()
{
    deleteTextures();
    CGGMemScope scope(textGlobeTextures);
    m_renderer->releaseSurface(&m_surface);
}
