/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CGTextureCornersC1ERK13SGTextureArea=0x092afc00 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13SGTextureAreaC1ERK17SGTexturePositionRK13SGTextureSize=0x080bc2a0 _ZN11CHBMapEntryIi13SGTexturePageEaSERKS1_=0x092b1d28 stderr=0x09a61720 fprintf=0x0804a7f0 __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN17CGTextureAreaListC1Ev=0x092afd1c _ZN17CGTextureAreaListD1Ev=0x092afbd0 _ZN11CHBMapEntryIi13SGTexturePageEC1ERKiRKS0_=0x092b0224 _ZN11CHBMapEntryIi13SGTexturePageED1Ev=0x092afbe8 _ZNK7CHBListI11CHBMapEntryIi13SGTexturePageEEixEi=0x092afe6c */
#pragma interface
#include "CGGMemTracker.h"
#include "CGTextureManager.h"

extern "C" {
void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glPixelStorei(int name, int value) __asm__("FUN_08048e58");
void glTexSubImage2D(int target, int level, int x, int y, int width, int height, int format, int type, const void *pixels) __asm__("FUN_0804bb84");
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type, const void *pixels) __asm__("FUN_080490f8");
int fprintf(void *file, const char *format, ...);
extern char stderr[];
}

extern CGGMemTracker memoryTracker __asm__("d_09d0b444");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern const char invalidTexture[] __asm__("s_09a028a8");
extern const char namingConsumer[] __asm__("s_09a028c8");

enum {
    GL_UNPACK_ALIGNMENT = 0xcf5,
    GL_TEXTURE_2D = 0xde1,
    GL_RGBA = 0x1908,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER,
    GL_TEXTURE_WRAP_S,
    GL_TEXTURE_WRAP_T,
    GL_UNSIGNED_SHORT_4_4_4_4 = 0x8033,
    GL_CLAMP_TO_EDGE = 0x812f
};

template <> CGTexturePageEntry::CHBMapEntry(const int &key, const SGTexturePage &page);
template <> CGTexturePageEntry::~CHBMapEntry();
template <> const CGTexturePageEntry &CHBList<CGTexturePageEntry>::operator[](int index) const;

class CGGMemConsumer {
public:
    CGGMemConsumer(const char *name) { memoryTracker.pushConsumer(name); }
    ~CGGMemConsumer() { memoryTracker.popConsumer(); }
};

void CGTextureManager::removeListeners()
{
    m_mutex.lock();
    for (int i = 0; i < m_listeners.m_count; i++) {
        m_listeners[i]->texturesRemoved(this);
        delete m_listeners[i];
    }
    m_listeners.resize(0, 0);
    m_mutex.unlock();
}

static inline int maximum(int a, int b)
{
    return a >= b ? a : b;
}

int CGTextureManager::update(const SGMapStyleTexture &texture, const void *pixels, const SGTextureSize &size,
    const SGTexturePosition &offset, int alignment)
{
    int isUpdated = 0;
    if (m_pages.find(CGTexturePageEntry(texture.m_texture, SGTexturePage())) == -1)
        hbAssertFailed(203, textureManagerFile);
    if (!pixels) {
        hbAssertFailed(205, textureManagerFile);
    } else {
        int width = size.width();
        int height = size.height();
        if (width > texture.m_width - 2)
            hbAssertFailed(210, textureManagerFile);
        if (height > texture.m_height - 2)
            hbAssertFailed(211, textureManagerFile);
        glBindTexture(GL_TEXTURE_2D, texture.m_texture);
        glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
        int format = GL_RGBA;
        int type = GL_UNSIGNED_SHORT_4_4_4_4;
        glTexSubImage2D(GL_TEXTURE_2D, 0, texture.m_x + offset.m_x + 1, texture.m_y + offset.m_y + 1, width, height,
            format, type, pixels);
        int count = maximum(width + 2, height + 2);
        char *border = new char[count * 4];
        for (int i = 0; i < count * 4; i++)
            border[i] = 0;
        glTexSubImage2D(GL_TEXTURE_2D, 0, texture.m_x + offset.m_x, texture.m_y + offset.m_y + height + 1, width + 2, 1,
            format, type, border);
        glTexSubImage2D(GL_TEXTURE_2D, 0, texture.m_x + offset.m_x, texture.m_y + offset.m_y, width + 2, 1,
            format, type, border);
        glTexSubImage2D(GL_TEXTURE_2D, 0, texture.m_x + offset.m_x, texture.m_y + offset.m_y + 1, 1, height,
            format, type, border);
        glTexSubImage2D(GL_TEXTURE_2D, 0, texture.m_x + offset.m_x + width + 1, texture.m_y + offset.m_y + 1, 1, height,
            format, type, border);
        delete[] border;
        if (alignment != 4)
            glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        isUpdated = 1;
    }
    return isUpdated;
}

int CGTextureManager::contains(const SGMapStyleTexture &texture)
{
    int index = m_pages.find(CGTexturePageEntry(texture.m_texture, SGTexturePage()));
    return index != -1;
}

void CGTextureManager::addListener(IGTextureListener *listener)
{
    m_mutex.lock();
    m_listeners.append(listener);
    m_mutex.unlock();
}

int CGTextureManager::allocate(const SGTextureSize &size, SGMapStyleTexture &texture)
{
    SGTexturePosition position;
    SGTextureSize bordered(size.width() + 2, size.height() + 2);
    texture.m_width = bordered.width();
    texture.m_height = bordered.height();
    lockMutex(&m_lock);
    for (int i = 0; i < m_pages.count(); i++) {
        if (pages()[i].m_value.m_areas.take(bordered, position)) {
            texture.m_x = position.m_x;
            texture.m_y = position.m_y;
            texture.m_texture = pages()[i].m_key;
            unlockMutex(&m_lock);
            return 1;
        }
    }
    unlockMutex(&m_lock);
    texture.clear();
    return 0;
}

void CGTextureManager::release(const SGMapStyleTexture &texture)
{
    int index = m_pages.find(CGTexturePageEntry(texture.m_texture, SGTexturePage()));
    if (index != -1) {
        SGTexturePage &page = const_cast<SGTexturePage &>(pages()[index].value());
        page.m_areas.release(SGTextureArea(SGTexturePosition(texture.m_x, texture.m_y), SGTextureSize(texture.m_width, texture.m_height)));
    } else {
        fprintf(stderr, invalidTexture);
        hbAssertFailed(160, textureManagerFile);
    }
}

unsigned CGTextureManager::createPage(SGTexturePage &page)
{
    page.m_format = GL_RGBA;
    unsigned texture;
    glGenTextures(1, &texture);
    CGGMemConsumer consumer(namingConsumer);
    memoryTracker.setTexture(texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    char *pixels = new char[1024 * 2048 * 2];
    memoryTracker.allocMglTexImage2D(0, page.m_format, 1024, 2048, 0, GL_UNSIGNED_SHORT_4_4_4_4);
    glTexImage2D(GL_TEXTURE_2D, 0, page.m_format, 1024, 2048, 0, GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, pixels);
    delete[] pixels;
    page.m_areas.release(SGTextureArea(SGTexturePosition(0, 0), SGTextureSize(1024, 2048)));
    return texture;
}

template CGTexturePageEntry &CGTexturePageEntry::operator=(const CGTexturePageEntry &other);
