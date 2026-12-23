/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CHBMapEntryI17SGLandmarkIconKeyiEC1Ev=0x092a4860 _ZN11CHBMapEntryI17SGLandmarkIconKeyiED1Ev=0x092a3ac8 */
#include "CHBTrace.h"
#include "CGLandmarkIconsStore.h"

extern const CHBTraceInfo traceLandmarkConvert __asm__("d_09d88f4c");
extern const CHBTraceInfo traceLandmarkBlit __asm__("d_09d88f40");
extern const char textEmptyConvert[] __asm__("s_09a014e4");
extern const char textEmptyBlit[] __asm__("s_09a014c4");
extern const char textUnsupportedFormat[] __asm__("s_09a014ac");

void convertLetterPixels(int buffer, int from, int format, int options, unsigned char **pixels, int width, int height, int flags) __asm__("FUN_0925871c");

template <> SGLandmarkImage &CHBList<SGLandmarkImage>::operator[](int index) __asm__("FUN_092a36cc");
template <> const SGLandmarkImage &CHBList<SGLandmarkImage>::operator[](int index) const __asm__("FUN_092a3b70");
template <> void CHBList<SGLandmarkImage>::resize(int count, const SGLandmarkImage &fill) __asm__("FUN_092a4764");
template <> const CGLandmarkIconEntry &CHBList<CGLandmarkIconEntry>::operator[](int index) const __asm__("FUN_092a3fc0");
template <> void CHBList<CGLandmarkIconEntry>::resize(int count, const CGLandmarkIconEntry &fill) __asm__("FUN_092a5b94");
template <> void CHBList<CGLandmarkIconEntry>::remove(int first, int last) __asm__("FUN_092a4cc4");
template <> unsigned &CHBList<unsigned>::operator[](int index) __asm__("FUN_0806baf8");
template <> void CHBList<unsigned>::insert(int index, int count, const unsigned *values) __asm__("FUN_0806bdc8");
template <> void CHBList<unsigned>::resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
void removeLastId(CHBList<unsigned> &list) __asm__("FUN_08833f1c");

inline int smaller(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void CGLandmarkIconsStore::convert(unsigned id, int format, int options, int buffer, unsigned char **const pixels, int width, int height)
{
    CHBTrace trace(&traceLandmarkConvert);
    CGSyncMutexLock lock(&m_mutex);
    SGLandmarkImage &image = m_images[id - 1];
    if (image.m_pixels) {
        *pixels = image.m_pixels;
        convertLetterPixels(buffer, 6, format, options, pixels, width, height, 0);
    } else {
        trace.warning(textEmptyConvert, id);
    }
}

int CGLandmarkIconsStore::blit(unsigned id, int format, unsigned char *to, int x, int y, int width, int height)
{
    CHBTrace trace(&traceLandmarkBlit);
    int isDone = 0;
    if (!to) {
        hbAssertFailed(123, iconsStoreFile);
    } else {
    CGSyncMutexLock lock(&m_mutex);
    SGLandmarkImage &image = m_images[id - 1];
    if (image.m_pixels) {
    int left = x < 0 ? -x : 0;
    int top = y < 0 ? -y : 0;
    int right = smaller(width - x, image.m_size.width());
    int bottom = smaller(height - y, image.m_size.height());
    isDone = 1;
    switch (format) {
    case 1:
        for (int row = top; row < bottom; row++) {
            for (int column = left; column < right; column++) {
                unsigned char *pixel = to + ((y + row) * width + x + column) * 4;
                int from = (row * image.m_size.width() + column) * 2;
                unsigned char low = image.m_pixels[from];
                int alpha = low & 15;
                int blue = low >> 4;
                unsigned char high = image.m_pixels[from + 1];
                int green = high & 15;
                int red = high >> 4;
                pixel[0] = red << 4 | red;
                pixel[1] = green << 4 | green;
                pixel[2] = blue << 4 | blue;
                pixel[3] = alpha << 4 | alpha;
            }
        }
        break;
    case 8:
        for (int row = top; row < bottom; row++) {
            for (int column = left; column < right; column++) {
                int from = (row * image.m_size.width() + column) * 2;
                int position = ((y + row) * width + x + column) * 2;
                to[position] = image.m_pixels[from];
                to[position + 1] = image.m_pixels[from + 1];
            }
        }
        break;
    default:
        trace.error(textUnsupportedFormat, format);
        isDone = 0;
    }
    } else {
        trace.warning(textEmptyBlit, id);
    }
    }
    return isDone;
}

int CGLandmarkIconsStore::texture(unsigned id, CGLandmarkRenderer *renderer)
{
    SGLandmarkImage &image = m_images[id - 1];
    if (!image.m_texture && image.m_size.width() && image.m_size.height())
        image.m_texture = renderer->createTexture(image.m_size.width(), image.m_size.height(), id, this);
    return image.m_texture;
}

void CGLandmarkIconsStore::releaseImage(unsigned id)
{
    SGLandmarkImage &image = m_images[id - 1];
    if (image.m_pixels)
        delete[] image.m_pixels;
    image.m_pixels = 0;
    image.m_0 = 0;
    image.m_4 = 0;
    image.m_size = SGLandmarkSize();
    m_releasedIds.insert(m_releasedIds.count(), 1, &id);
}

void CGLandmarkIconsStore::iconSize(unsigned id, SGLandmarkSize *size, SGLandmarkPoint *centre)
{
    CGSyncMutexLock lock(&m_mutex);
    const CHBList<SGLandmarkImage> &images = m_images;
    *size = images[id - 1].m_size;
    centre->m_x = size->m_width / 2;
    centre->m_y = size->m_height / 2;
}

void CGLandmarkIconsStore::picturesLoaded(SGLandmarkTileEvent *event)
{
    CGSyncMutexLock lock(&m_mutex);
    readPictures(event->m_tile);
}

unsigned CGLandmarkIconsStore::allocateImage()
{
    unsigned id;
    if (m_images.count() < m_images.m_capacity || m_freeIds.count() == 0) {
        id = m_images.count() + 1;
        m_images.resize(id, SGLandmarkImage());
    } else {
        id = m_freeIds[m_freeIds.count() - 1];
        removeLastId(m_freeIds);
    }
    return id;
}

void CGLandmarkIconsStore::tileRemoved(SGLandmarkEvent *event)
{
    CGSyncMutexLock lock(&m_mutex);
    const SGLandmarkIconInfo &info = event->m_info;
    if (!info.m_image.m_level) {
        for (int i = m_icons.count() - 1; i >= 0; i--) {
            const CHBList<CGLandmarkIconEntry> &icons = m_icons;
            if (event->m_info.m_tile == icons[i].m_key.m_tile) {
                releaseImage(icons[i].m_value);
                m_icons.remove(i, i);
            }
        }
    }
}

void CGLandmarkIconsStore::iconLoaded(SGLandmarkBuildingEvent *event)
{
    CGSyncMutexLock lock(&m_mutex);
    addIcons(event->m_tile);
}

void CGLandmarkIconsStore::clear()
{
    for (unsigned id = 1; id < m_images.count() + 1; id++)
        releaseImage(id);
    m_images.resize(0, SGLandmarkImage());
    m_icons.resize(0, CGLandmarkIconEntry());
    m_freeIds.resize(0, 0);
}
