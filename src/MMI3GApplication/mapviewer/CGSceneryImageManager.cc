/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN11CHBMapEntryI17CGSceneryImageKeyjEC1ERKS0_RKj=0x09367e34 _ZN11CHBMapEntryI17CGSceneryImageKeyjED1Ev=0x09367e5c _ZN21CGSceneryLoadedImagesC1Ev=0x09367b48 _ZN21CGSceneryLoadedImagesD1Ev=0x09367b6c _ZN21CGSceneryQueuedImagesC1Ev=0x09367e98 _ZN21CGSceneryQueuedImagesD1Ev=0x09367eb4 _ZN7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEE6removeEii=0x09368f24 _ZN7CHBListI21CGSceneryLoadedImagesE6resizeEiRKS0_=0x093686dc _ZN7CHBListI21CGSceneryLoadedImagesEixEi=0x093680c0 _ZN7CHBListI21CGSceneryQueuedImagesE6removeEii=0x09368804 _ZN7CHBListI21CGSceneryQueuedImagesE6resizeEiRKS0_=0x093689c8 _ZN7CHBListI21CGSceneryQueuedImagesEixEi=0x09368130 _ZN7CHBListI21CGSceneryTextureImageE4swapERS1_=0x09367e6c _ZN7CHBListI21CGSceneryTextureImageEC1Ev=0x09367af8 _ZN7CHBListI21CGSceneryTextureImageED1Ev=0x09367b20 _ZN7CHBListI21CGSceneryTextureImageEixEi=0x093680f8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEE4findERKS2_=0x093691e0 _ZNK7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEEixEi=0x09368088 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 __tls=0x0804a908 _ZN7CHBListI13CGHydraTileIdE6removeEii=0x08d145a0 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsEC1Eii=0x09368008 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsED1Ev=0x08d132a8 _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE12insertSortedERKS0_=0x08d15e38 _ZNK7CHBListI13CGHydraTileIdEixEi=0x08d1360c _ZN7CHBListI21CGSceneryTextureImageE6insertEiiPKS0_=0x09368d90 _ZN7CHBListI21CGSceneryTextureImageEC1Ei=0x09367dc0 _ZN11CHBMapEntryI17CGSceneryImageKeyjEC1Ev=0x093681a0 _ZN13CHBSortedListI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEE12insertSortedERKS2_=0x09369a98 _ZN7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEE6resizeEiRKS2_=0x09369f9c _ZN7CHBListI21CGSceneryLoadedImagesE6removeEii=0x09368518 _ZN7CHBListI13CGHydraTileIdE6resizeEiRKS0_=0x08d143a4 _ZNK7CHBListI21CGSceneryTextureImageEixEi=0x093680f8 */
#define CGSCENERYCONTAINER_FILE imageManagerFile
extern const char imageManagerFile[] __asm__("s_09a17fc0");
#include "CGSceneryImageManager.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

enum {
    GL_UNPACK_ALIGNMENT = 0x0cf5,
    GL_TEXTURE_2D = 0x0de1
};

extern template struct CHBList<CGHydraTileId>;
extern template struct CHBSortedList<CGHydraTileId, CGCompareTileIds>;

int glGetError() __asm__("FUN_0804b28c");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glDeleteTextures(int count, const int *textures) __asm__("FUN_0804cbd0");
void glPixelStorei(int name, int value) __asm__("FUN_08048e58");
void glTexSubImage2D(int target, int level, int x, int y, int width, int height, int format, int type,
                     const void *pixels) __asm__("FUN_0804bb84");
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type,
                  const void *pixels) __asm__("FUN_080490f8");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString imageManagerConsumer __asm__("d_09d8c3ec");
extern const CHBTraceInfo traceCheckAllocTexture __asm__("d_09d8c3f0");
extern const CHBTraceInfo traceFreeUnusedTextures __asm__("d_09d8c3fc");
extern const CHBTraceInfo traceBindTexture __asm__("d_09d8c408");
extern const CHBTraceInfo traceCreateNextTexture __asm__("d_09d8c420");
extern const char textErrorBeforeSubImage[] __asm__("s_09a18198");
extern const char textErrorAtSubImage[] __asm__("s_09a181b8");
extern const char textCreatedTexture[] __asm__("s_09a18204");
extern const char textDeletingTexture[] __asm__("s_09a18244");
extern const char textMemoryUsed[] __asm__("s_09a17f08");
extern const char textErrorBeforeImage[] __asm__("s_09a17f20");
extern const char textNotAllocated[] __asm__("s_09a17f44");
extern const char textOverLimit[] __asm__("s_09a17f84");
extern const char textStillVisible[] __asm__("s_09a17fdc");
extern const char textFreeing[] __asm__("s_09a1800c");
extern const char textErrorBeforeBind[] __asm__("s_09a18038");
extern const char textErrorAfterBind[] __asm__("s_09a18054");
extern const char textBindTexture[] __asm__("s_09a18070");
extern const char textNotCreated[] __asm__("s_09a1809c");

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

inline int findTexture(const CGSceneryImageTextureMap &textures, const CGSceneryImageKey &key)
{
    return textures.find(CGSceneryImageTexture(key, 0));
}

inline int addTexture(CGSceneryImageTextureMap &textures, const CGSceneryImageKey &key, const unsigned &texture)
{
    return textures.insertSorted(CGSceneryImageTexture(key, texture));
}

int CGSceneryImageManager::isUpdateNeeded() const
{
    CGSyncMutexLock lock(&m_mutex);
    bool isIdle = m_queue.count() == 0;
    return !isIdle;
}

int CGSceneryImageManager::allocateTexture(int width, int height, int format, int type)
{
    CHBTrace trace(&traceCheckAllocTexture);
    memTracker.allocMglTexImage2D(0, format, width, height, 0, type);
    unsigned memory = memTracker.getTextureMemory(imageManagerConsumer, 0);
    int isAllocated = 0;
    if (memory <= m_memoryLimit) {
        trace.info(textMemoryUsed, memory);
        int error = glGetError();
        if (error)
            trace.error(textErrorBeforeImage, glErrorName(error));
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, type, 0);
        error = glGetError();
        if (error)
            trace.error(textNotAllocated, width, height, format, type,
                        glErrorName(error));
        else
            isAllocated = 1;
    } else {
        trace.warning(textOverLimit, width, height, m_memoryLimit,
                      memory - m_memoryLimit);
    }
    return isAllocated;
}

int CGSceneryImageManager::processImages()
{
    int isProcessed = 0;
    CGSceneryTextureImageList images;
    CGSceneryContainerPointer<CGSceneryImageContainer> container;
    m_mutex.lock();
    if (m_queue.count() != 0) {
        container = m_queue[0].m_container;
        images.swap(m_queue[0].m_images);
        m_queue.remove(0, 0);
        m_queue.resize(m_queue.count() + 1, CGSceneryQueuedImages());
        m_queue.resize(m_queue.count() - 1, CGSceneryQueuedImages());
    }
    m_mutex.unlock();
    if (images.count() != 0) {
        isProcessed = 1;
        CGSceneryContainerPointer<CGSceneryImageContainer> &source = container;
        CGSceneryImageAccessor *accessor = static_cast<CGSceneryImageAccessor *>(source.m_container->m_accessor);
        if (!accessor) {
            hbAssertFailed(245, imageManagerFile);
        } else {
            for (int i = 0; i < images.count(); i++) {
                CGSceneryTextureImage &image = images[i];
                image.m_pixels = new short[(image.m_size.m_width * image.m_size.m_height * image.m_pixelSize + 1) / 2];
                accessor->readPixels(image.m_index, image.m_pixels);
            }
            m_mutex.lock();
            m_loaded.resize(m_loaded.count() + 1, CGSceneryLoadedImages());
            m_loaded[m_loaded.count() - 1].m_container = container.m_container->id();
            m_loaded[m_loaded.count() - 1].m_images.swap(images);
            m_mutex.unlock();
        }
    }
    return isProcessed;
}

int CGSceneryImageManager::releaseUnused(const CGHydraTileIdList &visible)
{
    CHBTrace trace(&traceFreeUnusedTextures);
    int isReleased = 0;
    CGSyncMutexLock lock(&m_mutex);
    CGGMemConsumer consumer(imageManagerConsumer);
    int unusedCount = m_containers.count() - visible.count();
    CGHydraTileIdList unused(0, unusedCount >= 0 ? unusedCount : 0);
    for (int i = m_containers.count() - 1; i >= 0; i--) {
        if (visible.find(m_containers.at(i)) < 0) {
            unused.insertSorted(m_containers.at(i));
            m_containers.remove(i, i);
        } else {
            trace.info(textStillVisible, m_containers.at(i).m_layer, m_containers.at(i).m_tile);
        }
    }
    if (unused.count() > 0) {
        for (int i = m_textures.count() - 1; i >= 0; i--) {
            if (unused.find(m_textures.at(i).key().m_container) >= 0) {
                if (trace.isEnabled(64))
                    trace.debug(textFreeing, m_textures.at(i).value(),
                                m_textures.at(i).key().m_container.m_layer, m_textures.at(i).key().m_container.m_tile,
                                m_textures.at(i).key().m_index);
                int texture = m_textures.at(i).value();
                memTracker.freeMglDeleteTextures(1, &texture);
                glDeleteTextures(1, &texture);
                m_textures.remove(i, i);
                isReleased = 1;
            }
        }
    }
    return isReleased;
}

int CGSceneryImageManager::bind(const CGSceneryTextureId &texture, int *slot)
{
    CHBTrace trace(&traceBindTexture);
    int error = glGetError();
    if (error)
        trace.error(textErrorBeforeBind, glErrorName(error));
    int isBound = 0;
    CGSceneryImageKey key(CGHydraTileId(texture.m_layer, texture.m_tile), texture.m_index);
    CGSyncMutexLock lock(&m_mutex);
    const CGSceneryImageKey *current;
    if (*slot < 0 || *slot >= m_textures.count() || (current = &m_textures.at(*slot).key())->m_index != key.m_index
        || current->m_container.m_layer != key.m_container.m_layer
        || current->m_container.m_tile != key.m_container.m_tile)
        *slot = findTexture(m_textures, key);
    if (*slot >= 0) {
        unsigned name = m_textures.at(*slot).value();
        glBindTexture(GL_TEXTURE_2D, name);
        error = glGetError();
        if (error)
            trace.error(textErrorAfterBind, glErrorName(error));
        trace.info(textBindTexture, name, texture.m_layer, texture.m_tile, texture.m_index);
        isBound = 1;
    } else {
        trace.info(textNotCreated, texture.m_index, texture.m_layer,
                   texture.m_tile);
    }
    return isBound;
}

int CGSceneryImageManager::createNextTexture()
{
    CHBTrace trace(&traceCreateNextTexture);
    int isCreated = 0;
    CGSceneryTextureImageList images;
    CGHydraTileId container;
    m_mutex.lock();
    if (m_loaded.count() != 0) {
        container = m_loaded[0].m_container;
        images.swap(m_loaded[0].m_images);
        m_loaded.remove(0, 0);
        m_containers.insertSorted(container);
    }
    m_mutex.unlock();
    if (images.count() != 0) {
        isCreated = 1;
        for (int i = 0; i < images.count(); i++) {
            const CGSceneryTextureImage &image = static_cast<const CGSceneryTextureImageList &>(images)[i];
            m_mutex.lock();
            int isInserted = addTexture(m_textures, CGSceneryImageKey(container, image.m_index), image.m_texture);
            m_mutex.unlock();
            if (isInserted) {
                int error = glGetError();
                if (error)
                    trace.error(textErrorBeforeBind, glErrorName(error));
                glBindTexture(GL_TEXTURE_2D, image.m_texture);
                glPixelStorei(GL_UNPACK_ALIGNMENT, image.m_size.m_width % 4 ? 1 : 4);
                error = glGetError();
                if (error)
                    trace.error(textErrorBeforeSubImage, glErrorName(error));
                glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image.m_size.width(), image.m_size.height(), image.m_format,
                                image.m_type, image.m_pixels);
                glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                error = glGetError();
                if (error)
                    trace.error(textErrorAtSubImage, image.m_size.width(), image.m_size.height(), image.m_format,
                                image.m_type, image.m_pixels, glErrorName(error));
                trace.info(textCreatedTexture, image.m_texture, image.m_size.width(), image.m_size.height(),
                           container.m_layer, container.m_tile, image.m_index);
            } else {
                trace.info(textDeletingTexture, image.m_texture);
                glDeleteTextures(1, reinterpret_cast<const int *>(&image.m_texture));
            }
            delete[] image.m_pixels;
        }
    }
    return isCreated;
}

void CGSceneryImageManager::releaseAll()
{
    CGSyncMutexLock lock(&m_mutex);
    CGGMemConsumer consumer(imageManagerConsumer);
    for (int i = 0; i < m_textures.count(); i++) {
        int texture = m_textures.at(i).value();
        memTracker.freeMglDeleteTextures(1, &texture);
        glDeleteTextures(1, &texture);
    }
    m_containers.removeAll();
    m_textures.removeAll();
}
