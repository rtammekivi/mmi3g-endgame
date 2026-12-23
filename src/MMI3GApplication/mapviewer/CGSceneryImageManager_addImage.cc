/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN11CHBMapEntryI17CGSceneryImageKeyjEC1ERKS0_RKj=0x09367e34 _ZN11CHBMapEntryI17CGSceneryImageKeyjED1Ev=0x09367e5c _ZN21CGSceneryLoadedImagesC1Ev=0x09367b48 _ZN21CGSceneryLoadedImagesD1Ev=0x09367b6c _ZN21CGSceneryQueuedImagesC1Ev=0x09367e98 _ZN21CGSceneryQueuedImagesD1Ev=0x09367eb4 _ZN7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEE6removeEii=0x09368f24 _ZN7CHBListI21CGSceneryLoadedImagesE6resizeEiRKS0_=0x093686dc _ZN7CHBListI21CGSceneryLoadedImagesEixEi=0x093680c0 _ZN7CHBListI21CGSceneryQueuedImagesE6removeEii=0x09368804 _ZN7CHBListI21CGSceneryQueuedImagesE6resizeEiRKS0_=0x093689c8 _ZN7CHBListI21CGSceneryQueuedImagesEixEi=0x09368130 _ZN7CHBListI21CGSceneryTextureImageE4swapERS1_=0x09367e6c _ZN7CHBListI21CGSceneryTextureImageEC1Ev=0x09367af8 _ZN7CHBListI21CGSceneryTextureImageED1Ev=0x09367b20 _ZN7CHBListI21CGSceneryTextureImageEixEi=0x093680f8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryI17CGSceneryImageKeyjE17CHBCompareEntriesIS2_18CGCompareImageKeysEE4findERKS2_=0x093691e0 _ZNK7CHBListI11CHBMapEntryI17CGSceneryImageKeyjEEixEi=0x09368088 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 __tls=0x0804a908 _ZN7CHBListI13CGHydraTileIdE6removeEii=0x08d145a0 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsEC1Eii=0x09368008 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsED1Ev=0x08d132a8 _ZNK13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE4findERKS0_=0x08d14500 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsE12insertSortedERKS0_=0x08d15e38 _ZNK7CHBListI13CGHydraTileIdEixEi=0x08d1360c _ZN7CHBListI21CGSceneryTextureImageE6insertEiiPKS0_=0x09368d90 _ZN7CHBListI21CGSceneryTextureImageEC1Ei=0x09367dc0 .rodata=0x09a180d8 */
#define CGSCENERYCONTAINER_FILE imageManagerFile
extern const char imageManagerFile[] __asm__("s_09a17fc0");
#include "CGSceneryImageManager.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

enum {
    GL_TEXTURE_2D = 0x0de1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_RGB = 0x1907,
    GL_RGBA = 0x1908,
    GL_UNSIGNED_SHORT_4_4_4_4 = 0x8033,
    GL_UNSIGNED_SHORT_5_5_5_1 = 0x8034
};

extern template struct CHBList<CGHydraTileId>;
extern template struct CHBSortedList<CGHydraTileId, CGCompareTileIds>;
template <> CGSceneryTextureImageList::CHBList(int capacity);
template <> void CGSceneryTextureImageList::insert(int index, int count, const CGSceneryTextureImage *values);

int glGetError() __asm__("FUN_0804b28c");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
void glDeleteTextures(int count, const int *textures) __asm__("FUN_0804cbd0");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBString imageManagerConsumer __asm__("d_09d8c3ec");
extern const CHBTraceInfo traceAddImage __asm__("d_09d8c414");
extern const char textErrorAfterGenerate[] __asm__("s_09a180e0");
extern const char textUnsupportedFormat[] __asm__("s_09a18104");
extern const char textFormats[] __asm__("s_09a18120");
extern const char textNotCreated[] __asm__("s_09a18154");

class CGGMemConsumer {
public:
    CGGMemConsumer(const CHBString &consumer) { memTracker.pushConsumer(consumer); }
    ~CGGMemConsumer() { memTracker.popConsumer(); }
};

enum { FORMAT_4444 = 114, FORMAT_5551 = 115, FORMAT_888 = 130, FORMAT_8888 = 178 };

inline int findTexture(const CGSceneryImageTextureMap &textures, const CGSceneryImageKey &key)
{
    return textures.find(CGSceneryImageTexture(key, 0));
}

int CGSceneryImageManager::addImage(const CGSceneryContainerPointer<CGSceneryImageContainer> &container)
{
    CHBTrace trace(&traceAddImage);
    int isComplete = 1;
    CGSceneryImageAccessor *accessor = static_cast<CGSceneryImageAccessor *>(container.m_container->m_accessor);
    if (!accessor) {
        hbAssertFailed(97, imageManagerFile);
    } else {
        CGSyncMutexLock lock(&m_mutex);
        const CGHydraTileId &id = container.m_container->id();
        CGGMemConsumer consumer(imageManagerConsumer);
        CGSceneryTextureImageList images(accessor->count());
        for (unsigned i = 0; i < accessor->count(); i++) {
            if (findTexture(m_textures, CGSceneryImageKey(id, i)) < 0) {
                CGSceneryTextureImage image;
                CGSceneryImageInfo info = {0, 0, 255};
                accessor->readInfo(i, info);
                glGenTextures(1, &image.m_texture);
                int error = glGetError();
                if (error)
                    trace.error(textErrorAfterGenerate, glErrorName(error));
                memTracker.setTexture(image.m_texture);
                image.m_size.m_width = info.m_width;
                image.m_size.m_height = info.m_height;
                image.m_index = i;
                image.m_type = GL_UNSIGNED_BYTE;
                image.m_format = GL_RGB;
                image.m_pixelSize = 4;
                switch (info.m_format) {
                case FORMAT_5551:
                    image.m_format = GL_RGBA;
                    image.m_type = GL_UNSIGNED_SHORT_5_5_5_1;
                    image.m_pixelSize = 2;
                    break;
                case FORMAT_4444:
                    image.m_format = GL_RGBA;
                    image.m_type = GL_UNSIGNED_SHORT_4_4_4_4;
                    image.m_pixelSize = 2;
                    break;
                case FORMAT_8888:
                    image.m_format = GL_RGBA;
                    image.m_type = GL_UNSIGNED_BYTE;
                    image.m_pixelSize = 4;
                    break;
                case FORMAT_888:
                    image.m_format = GL_RGB;
                    image.m_type = GL_UNSIGNED_BYTE;
                    image.m_pixelSize = 3;
                    break;
                default:
                    trace.warning(textUnsupportedFormat, info.m_format);
                    break;
                }
                trace.info(textFormats, info.m_format, image.m_format, image.m_type);
                glBindTexture(GL_TEXTURE_2D, image.m_texture);
                if (allocateTexture(image.m_size.width(), image.m_size.height(), image.m_format, image.m_type)) {
                    images.insert(images.count(), 1, &image);
                } else {
                    const CGSceneryImageContainer *failed = container.m_container;
                    trace.warning(textNotCreated, image.m_size.width(), image.m_size.height(), failed->m_id.m_layer,
                                  failed->m_id.m_tile, i);
                    memTracker.freeMglDeleteTextures(1, reinterpret_cast<const int *>(&image.m_texture));
                    glDeleteTextures(1, reinterpret_cast<const int *>(&image.m_texture));
                    isComplete = 0;
                    break;
                }
            }
        }
        if (images.count() != 0) {
            m_queue.resize(m_queue.count() + 1, CGSceneryQueuedImages());
            m_queue[m_queue.count() - 1].m_container = container;
            m_queue[m_queue.count() - 1].m_images.swap(images);
        }
    }
    return isComplete;
}
