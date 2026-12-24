/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeRenderer.h"
#include "CGGRTile.h"

extern int renderOptions __asm__("d_09a5f64c");

enum { IsRotated = 1, IsMoved = 8 };
enum { SkipMap = 1 };

void CGGlobeRenderer::setView(const SGGlobeHeightArea &area, unsigned count, CGGRTile *const *tiles, const CGGlobeCamera &camera, int changes)
{
    const SGGlobePoint &pixel = camera.pose().pixel();
    const SGGlobePoint &oldPixel = m_camera.pose().pixel();
    SGGlobePoint offset(pixel.m_x - oldPixel.m_x, pixel.m_y - oldPixel.m_y);
    if ((renderOptions & SkipMap) > 0)
        return;
    int allChanges = changes;
    if (camera.distance() != m_camera.distance() || camera.pose().heading() != m_camera.pose().heading())
        allChanges = changes | IsRotated;
    if (offset != SGGlobePoint(0, 0))
        allChanges |= IsMoved;
    if (!((renderOptions & SkipMap) > 0)) {
        bool isTileChanged = m_tileCount != count;
        if (tiles) {
            for (unsigned i = 0; i < count; i++) {
                if (tiles[i] && !tiles[i]->m_68)
                    isTileChanged = 1;
            }
        }
        m_rectState.m_isTileChanged = m_rectState.m_isTileChanged || isTileChanged;
        m_rectState.m_changes |= allChanges;
        m_camera = camera;
        updateBufferedRect(area);
        if (tiles) {
            m_context.m_device->m_mutex.lock();
            m_context.m_surface->prepare(m_context.m_device->m_size);
            doNaming(tiles, count, offset);
            m_context.m_device->m_mutex.unlock();
        }
    }
}
