/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN12CGNamingTileC1Ev=0x092a30a4 _ZN19CGNamingTileContentD1Ev=0x0925a654 _ZN12CGNamingRectC1ERKS_=0x08121ba0 */
#include "CG25DNamingCtrl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a70c");
extern const char textDoNaming[] __asm__("s_09a0ead8");
extern const char textDoNamingStep[] __asm__("s_09a0eb34");

void CG25DNamingCtrl::doNaming(CGNamingDisplay *display, const CGNamingView &view, const CGNamingTarget &target,
    CGNamingTileSource **sources, int count, int width, int height, int style, int language)
{
    CHBTrace trace(&traceDoNaming);
    if (sources && m_renderer) {
        CGNamingTile *tiles = new CGNamingTile[count];
        for (int i = 0; i < count; i++) {
            if (sources[i]) {
                tiles[i] = sources[i]->tile();
                tiles[i].m_isVisible = m_area.intersects(sources[i]->tile().m_area);
            }
        }
        int isOutdated = 0;
        if (((m_flags >> 4) & 1) || m_isChanged || m_isMoved)
            isOutdated = 1;
        trace.info(textDoNaming, m_flags, m_state, area().x(), area().y(), area().size().width(), area().size().height(), isOutdated);
        if (m_camera) {
            m_renderer->startNaming(target, view, tiles, count, m_state, style, language, m_flags, height, width, isOutdated ? -1 : 0,
                m_camera->transform());
            m_flags = 0;
            m_state = 0;
            m_isChanged = 0;
            m_isMoved = 0;
            if (m_context) {
                m_context->m_lock.lock();
                display->activate(m_context);
            }
            while (m_renderer->doNamingStep())
                trace.info(textDoNamingStep);
            if (m_context) {
                display->deactivate();
                m_context->m_lock.unlock();
            }
            m_renderer->finishNaming();
        }
        delete[] tiles;
    }
}
