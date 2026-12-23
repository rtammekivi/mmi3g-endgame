/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIP15SGRendererImageE6insertEiiPKS1_=0x09301770 */
#include "CGGRTile.h"
#include "CGGlobeRenderer.h"

extern const char fileCGRenderer[] __asm__("s_09a0d9b8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void drawTile(CGGRTile *tile, int context) __asm__("FUN_092d2888");
void postStatus(const int &status) __asm__("FUN_08d17b34");

struct SGRendererImage {
    int m_0[25];
    int m_index;
};

enum { DataMissing = 4 };

void CGGlobeRendererBase::drawTile(CGGRTile *tile, int context)
{
    if (!tile)
        hbAssertFailed(352, fileCGRenderer);
    else
        ::drawTile(tile, context);
}

void CGGlobeRendererBase::touchTile(CGGRTile *tile, int index, const SGGRPosition &position, int vector, int mode)
{
    if (tile)
        tile->touch(index, position, vector, (int)m_context.m_factory);
}

template <> void CHBList<SGRendererImage *>::insert(int index, int n, SGRendererImage *const *values);

void CGGlobeRendererBase::addImage(SGRendererImage *image)
{
    if (image) {
        image->m_index = -1;
        CHBList<SGRendererImage *> *images = m_context.m_images;
        images->insert(images->count(), 1, &image);
    }
}
