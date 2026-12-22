/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CAreaBitmapD1Ev=0x08c74f10 _ZdaPv=0x0807e79c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceAreaTexture __asm__("d_09d8567c");
extern const char s_099fc484[];
extern const char s_099fc42c[];

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void operator delete[](void *memory);

struct SAreaIcon {
    int m_0[3];
    int m_width;
    int m_height;
    int m_20[3];
    int m_hasAlpha;
};

extern SAreaIcon emptyAreaIcon __asm__("d_09d0ad18");

class CAreaBitmap {
public:
    CAreaBitmap() : m_icon(&emptyAreaIcon) {}
    ~CAreaBitmap();
    int width() const { return m_icon->m_width; }
    int height() const { return m_icon->m_height; }
    int hasAlpha() const { return m_icon->m_hasAlpha != 0; }

private:
    SAreaIcon *m_icon;
};

class CAreaIconRenderer {
public:
    virtual void renderer0();
    virtual void renderer1();
    virtual void renderer2();
    virtual void renderer3();
    virtual void renderer4();
    virtual void renderer5();
    virtual void renderer6();
    virtual void render(CAreaBitmap &bitmap, int variant, int format, unsigned char **pixels, int *size,
                        int *isAllocated);
    int load(int id, CAreaBitmap &bitmap, int &variant) __asm__("FUN_08d1e180");
};

class CAreaTextureDevice {
public:
    virtual void device0();
    virtual void device1();
    virtual void device2();
    virtual void device3();
    virtual void device4();
    virtual void device5();
    virtual void device6();
    virtual void device7();
    virtual void device8();
    virtual void device9();
    virtual void device10();
    virtual void device11();
    virtual void device12();
    virtual void device13();
    virtual void device14();
    virtual void device15();
    virtual void device16();
    virtual void device17();
    virtual void device18();
    virtual void device19();
    virtual void device20();
    virtual void device21();
    virtual void device22();
    virtual void device23();
    virtual void device24();
    virtual void device25();
    virtual void device26();
    virtual void device27();
    virtual void device28();
    virtual void device29();
    virtual void device30();
    virtual void device31();
    virtual void device32();
    virtual void device33();
    virtual unsigned create(int width, int height, int hasAlpha, unsigned char *pixels);
};

class CAreaStyleContext {
public:
    unsigned char *lockBuffer(int size) __asm__("FUN_0926b7f0");
    void unlockBuffer() __asm__("FUN_0926b7b0");

    int m_0[5];
    CAreaIconRenderer *m_renderer;
    CAreaTextureDevice *m_device;
};

class CGMapStyleAreaHandler {
public:
    unsigned texture(unsigned index) __asm__("FUN_09272470");

private:
    enum { FormatAlpha = 8, FormatOpaque = 9 };

    CAreaStyleContext *m_context;
    int m_4[5];
    unsigned *m_textures;
    unsigned m_count;
    int *m_icons;
};

unsigned CGMapStyleAreaHandler::texture(unsigned index)
{
    CHBTrace trace(&traceAreaTexture);
    unsigned result = 0;
    trace.info(s_099fc484, index);
    if (m_textures && m_icons && index < m_count) {
        if (!m_textures[index]) {
            CAreaBitmap bitmap;
            int variant;
            unsigned char *pixels;
            int size;
            int isAllocated;
            isAllocated = 0;
            size = 0;
            variant = 0;
            if (m_context->m_renderer->load(m_icons[index], bitmap, variant)) {
                int hasAlpha;
                int format;
                if (bitmap.hasAlpha()) {
                    hasAlpha = 1;
                    format = FormatAlpha;
                } else {
                    hasAlpha = 0;
                    format = FormatOpaque;
                }
                unsigned char *buffer = m_context->lockBuffer(bitmap.width() * bitmap.height());
                pixels = buffer;
                if (buffer) {
                    m_context->m_renderer->render(bitmap, variant, format, &pixels, &size, &isAllocated);
                    m_textures[index] = m_context->m_device->create(bitmap.width(), bitmap.height(), hasAlpha, pixels);
                }
                if (isAllocated == 1) {
                    if (buffer == pixels)
                        hbAssertFailed(302, s_099fc42c);
                    delete[] pixels;
                }
                m_context->unlockBuffer();
            }
        }
        result = m_textures[index];
    }
    return result;
}
