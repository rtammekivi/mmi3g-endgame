/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN7CHBListIP15SGRendererImageE6insertEiiPKS1_=0x09301770 */
#include "CG3DRenderer.h"

struct SGRendererImage {
    int m_0[25];
    int m_index;
};

template <> void CHBList<SGRendererImage *>::insert(int index, int n, SGRendererImage *const *values);
void removeImage(CHBList<SGRendererImage *> *images, SGRendererImage *const &image) __asm__("FUN_092ff7fc");

static inline void append(CHBList<SGRendererImage *> *images, SGRendererImage *const &image)
{
    images->insert(images->count(), 1, &image);
}

void CG3DRenderer::addImage(SGRendererImage *image)
{
    if (image) {
        m_mutex.lock();
        if (!m_isPerspective)
            image->m_index = -1;
        append(m_context.m_images, image);
        if (m_isDrawing)
            m_isImageListChanged = 1;
        m_mutex.unlock();
    }
}

void CG3DRenderer::removeImage(SGRendererImage *image)
{
    m_mutex.lock();
    ::removeImage(m_context.m_images, image);
    if (m_isDrawing)
        m_isImageListChanged = 1;
    m_mutex.unlock();
}

int CG3DRenderer::allocateTexture(const SGTextureSize &size)
{
    int isAllocated = 0;
    if (m_textures) {
        m_mutex.lock();
        m_textures->removeListeners();
        isAllocated = m_textures->allocate(size, m_texture);
        m_mutex.unlock();
    }
    return isAllocated;
}
