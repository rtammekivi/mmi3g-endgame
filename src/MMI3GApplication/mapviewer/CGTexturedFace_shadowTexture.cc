/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 printf=0x08048fc4 glGetError=0x0804b28c sqrtf=0x08049788 _FSin=0x0804a10c */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

extern const char texturedFaceFile[] __asm__("s_09a02390");
extern const char textShadowError[] __asm__("s_09a023a4");

extern "C" {
int printf(const char *format, ...);
int glGetError();
float sqrtf(float value);
float _FSin(float value, unsigned quadrant);
}

struct SGTextureSize {
    SGTextureSize(int width, int height) : m_width(width), m_height(height) {}
    ~SGTextureSize() {}

    int m_width;
    int m_height;
};

struct SGTexturePosition {
    SGTexturePosition(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct CGFaceTexture {
    int texture() const { return m_texture; }

    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

class CGTextureManager {
public:
    int allocate(const SGTextureSize &size, CGFaceTexture *texture) __asm__("FUN_092b12b4");
    int upload(CGFaceTexture *texture, const unsigned short *pixels, const SGTextureSize &size, const SGTexturePosition &position, int format)
        __asm__("FUN_092b0790");
};

enum { ShadowSize = 16 };

class CGTexturedFace {
public:
    void createShadowTexture(CGTextureManager &textures) __asm__("FUN_092ad238");

private:
    int m_0[49];
    CGFaceTexture m_shadow;
};

void CGTexturedFace::createShadowTexture(CGTextureManager &textures)
{
    if (m_shadow.m_texture) {
        hbAssertFailed(577, texturedFaceFile);
        return;
    }
    SGTextureSize size(ShadowSize, ShadowSize);
    unsigned short pixels[ShadowSize * ShadowSize];
    if (textures.allocate(size, &m_shadow)) {
        for (int y = 0; y < ShadowSize; y++) {
            float distanceY = y - 7.5f;
            for (int x = 0; x < ShadowSize; x++) {
                float distanceX = x - 7.5f;
                float distance = sqrtf(distanceX * distanceX + distanceY * distanceY);
                pixels[y * ShadowSize + x] = distance < 7.5f ? (int)(7.5f + 7.5f * _FSin((float)(distance / 7.5f * 3.1415926535897931), 1)) : 0;
            }
        }
        textures.upload(&m_shadow, pixels, size, SGTexturePosition(0, 0), 4);
        int error = glGetError();
        if (error)
            printf(textShadowError, glErrorName(error));
    }
}
