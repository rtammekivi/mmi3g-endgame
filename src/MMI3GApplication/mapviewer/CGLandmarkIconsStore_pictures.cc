/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGLandmarkIconsStore.h"

extern const CHBTraceInfo traceLandmarkRead __asm__("d_09d88f28");
extern const CHBTraceInfo traceLandmarkDump __asm__("d_09d88f10");
extern const CHBTraceInfo traceLandmarkPlace __asm__("d_09d88f1c");
extern const char textReading[] __asm__("s_09a01504");
extern const char textUnsupportedPixels[] __asm__("s_09a01528");
extern const char textIcon[] __asm__("s_09a01548");
extern const char textIconColor[] __asm__("s_09a015a8");
extern const char textLoadedColor[] __asm__("s_09a01598");
extern const char textMissingColor[] __asm__("s_09a015a0");
extern const char textPlacement[] __asm__("s_09a015b8");

enum { PixelFormat4444 = 114 };

template <> SGLandmarkImage &CHBList<SGLandmarkImage>::operator[](int index) __asm__("FUN_092a36cc");
template <> const SGLandmarkImage &CHBList<SGLandmarkImage>::operator[](int index) const __asm__("FUN_092a3b70");
template <> const CGLandmarkIconEntry &CHBList<CGLandmarkIconEntry>::operator[](int index) const __asm__("FUN_092a3fc0");
template <> void CHBList<SGLandmarkPlacement>::resize(int count, const SGLandmarkPlacement &fill) __asm__("FUN_092a3de0");
template <> void CHBList<SGLandmarkPlacement>::reserve(int count) __asm__("FUN_092a3d30");
template <> void CHBList<SGLandmarkPlacement>::insert(int index, int count, const SGLandmarkPlacement *values) __asm__("FUN_092a3e64");
template <> unsigned &CHBList<unsigned>::operator[](int index) __asm__("FUN_0806baf8");
template <> void CHBList<unsigned>::insert(int index, int count, const unsigned *values) __asm__("FUN_0806bdc8");
template <> void CHBList<unsigned>::resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");

inline const CGLandmarkIconEntry &CGLandmarkIconsStore::icon(int index) const
{
    return m_icons[index];
}

inline const SGLandmarkImage &CGLandmarkIconsStore::image(int index) const
{
    return m_images[index];
}

void CGLandmarkIconsStore::readPictures(const CGLandmarkTilePointer &tile)
{
    CHBTrace trace(&traceLandmarkRead);
    for (int i = 0; i < m_icons.count(); i++) {
        const CGLandmarkIconEntry &entry = icon(i);
        if (tile->m_tile == entry.m_key.m_image) {
            SGLandmarkImage &image = m_images[icon(i).m_value - 1];
            CGLandmarkTileSource *source = tile->m_source;
            if (!source) {
                hbAssertFailed(383, iconsStoreFile);
            } else {
                SGLandmarkPicture picture;
                source->picture(entry.m_key.m_size, &picture);
                image.m_size.setWidth(picture.m_width);
                image.m_size.setHeight(picture.m_height);
                if (picture.m_format == PixelFormat4444) {
                    trace.info(textReading, entry.m_key.m_image.m_level, entry.m_key.m_image.m_id, entry.m_key.m_size, image.m_size.width(), image.m_size.height());
                    image.m_pixels = new unsigned char[image.m_size.width() * image.m_size.height() * 2];
                } else {
                    trace.error(textUnsupportedPixels, picture.m_format);
                }
                if (image.m_pixels)
                    source->readPicture(entry.m_key.m_size, image.m_pixels);
            }
        }
    }
}

void CGLandmarkIconsStore::traceIcons() const
{
    CHBTrace trace(&traceLandmarkDump);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < m_icons.count(); i++) {
            trace.info(textIcon, icon(i).m_key.m_tile.m_level, icon(i).m_key.m_tile.m_id, icon(i).m_key.m_image.m_level,
                       icon(i).m_key.m_image.m_id, icon(i).m_key.m_size, icon(i).m_value, image(icon(i).m_value - 1).x(),
                       image(icon(i).m_value - 1).y(), image(icon(i).m_value - 1).m_size.width(),
                       image(icon(i).m_value - 1).m_size.height());
            trace.info(textIconColor, image(icon(i).m_value - 1).x(), image(icon(i).m_value - 1).y(),
                       image(icon(i).m_value - 1).m_pixels ? textLoadedColor : textMissingColor);
        }
    }
}

void CGLandmarkIconsStore::placeIcons(CHBList<SGLandmarkPlacement> &placements)
{
    CHBTrace trace(&traceLandmarkPlace);
    CGSyncMutexLock lock(&m_mutex);
    placements.resize(0, SGLandmarkPlacement());
    placements.reserve(m_images.count());
    for (int i = 0; i < m_images.count(); i++) {
        int id = i + 1;
        trace.info(textPlacement, id, m_images[i].x(), m_images[i].y(), m_images[i].m_size.width(), m_images[i].m_size.height());
        if (m_images[i].m_pixels) {
            SGLandmarkPlacement placement(m_images[i], id, this);
            placements.insert(placements.count(), 1, &placement);
        }
    }
    if (m_releasedIds.count()) {
        m_freeIds.insert(m_freeIds.count(), m_releasedIds.count(), &m_releasedIds[0]);
        m_releasedIds.resize(0, 0);
    }
    traceIcons();
}
