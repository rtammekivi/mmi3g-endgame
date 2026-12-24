/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN17SGGlobeHeightAreaC1ERK13SGGlobeVectorRK13SGGlobeExtent=0x092e54c8 */
#include "CG3DRenderer.h"

extern const CHBTraceInfo traceInitTerrain __asm__("d_09d89fc8");
extern const char textCreateTerrain[] __asm__("s_09a0ad04");
extern const char textNoTerrain[] __asm__("s_09a0ad18");

void CG3DRenderer::initializeTerrain()
{
    CHBTrace trace(&traceInitTerrain);
    if (!m_terrain) {
        hbAssertFailed(550, fileCG3DRenderer);
    } else {
        CScreenRect area;
        if (m_terrain->area(area))
            return;
        m_heightArea = SGGlobeHeightArea(SGGlobeVector(area.x() * 72000.0f / 1e7f, area.y() * 111111.11f / 1e7f), SGGlobeExtent(area.size().width() * 72000.0f / 1e7f, area.size().height() * 111111.11f / 1e7f));
        resetTiles();
        int count = 0;
        if (!m_terrain->cornerCount(count)) {
            m_meshSource = new CG3DMeshSource(m_terrain, count);
            trace.info(textCreateTerrain);
        } else {
            trace.info(textNoTerrain);
            return;
        }
    }
}
