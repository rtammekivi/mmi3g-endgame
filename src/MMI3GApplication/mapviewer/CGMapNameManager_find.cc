/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-force-mem -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNamingTileCollection.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"
#include "CGMapStatistics.h"

extern const CHBTraceInfo traceFindPositionsIntern __asm__("d_09d85b38");
extern const char s_099fecdc[] __asm__("s_099fecdc");
extern const char s_099fecf0[] __asm__("s_099fecf0");
extern const char s_099fed40[] __asm__("s_099fed40");
extern const char s_099fed78[] __asm__("s_099fed78");
extern const char s_099fed90[] __asm__("s_099fed90");
extern const char s_099fedb8[] __asm__("s_099fedb8");
extern const char s_099fee08[] __asm__("s_099fee08");

int CGMapNameManager::findPositions(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindPositionsIntern);
    if (trace.isEnabled(8)) {
        mapTestTimers.start(s_099fecdc, mapNameFile, s_099fecdc, 2271, 1);
        trace.info(s_099fecf0, m_priority, m_newKinds);
        trace.info(s_099fed40, m_names[9].count());
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[9].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next)
            trace.info(s_099fed78, name->m_geoPosition.m_x, name->m_geoPosition.m_y, name->isShown());
    }
    int isFinished = 1;
    view->m_style = (CGMapNameStyle *)m_styles;
    view->m_collision = collisions();
    if (m_priority >= 0) {
        unsigned type = m_drawnTypes[m_priority + 1];
        if (!m_subStep)
            selectTiles(type, *view);
        if (type == CategoryPoi) {
            if (!m_subStep) {
                if (m_isStateChanged) {
                    releaseNames(m_device, CategoryPoi);
                    collisions()->removeType(CategoryPoi);
                    m_collection->clearMarks(CategoryPoi);
                    m_names[CategoryPoi].clear();
                    trace.info(s_099fed90);
                    m_isPoiSearchLimited = 1;
                } else {
                    m_subStep = 1;
                }
            }
            if (m_subStep == 1) {
                if (hasInt(m_updatedKinds, CategoryPoi) && !m_redrawSteps && !m_isContainerOpen) {
                    if (updateNames(CategoryPoi, view)) {
                        if (!m_isJustRotated || m_newFlags.m_hasPois)
                            releaseHidden(CategoryPoi);
                    } else {
                        isFinished = 0;
                    }
                } else {
                    m_subStep = 2;
                }
            }
            trace.info(s_099fedb8, m_isJustRotated, m_redrawSteps, m_isContainerOpen);
            if (m_subStep == 2) {
                if ((m_newFlags.m_hasPois || m_isStateChanged || (hasInt(m_updatedKinds, CategoryPoi) && !m_isJustRotated)) &&
                    !m_redrawSteps && !m_isContainerOpen && m_visibleKinds[CategoryPoi])
                    isFinished = findPoiPositions(view);
                else
                    m_subStep = 3;
            }
            if (m_subStep == 3)
                updateContainer(view);
        }
        if (type <= 1) {
            if (m_visibleKinds[type]) {
                if (m_subStep <= 1) {
                    if (hasMask(m_updatedKinds, 1 << type)) {
                        if (updateNames(type, view)) {
                            if (!m_isJustRotated || hasMask(m_newKinds, 1 << type))
                                releaseHidden(type);
                            m_subStep = 1;
                        } else {
                            isFinished = 0;
                        }
                    } else {
                        m_subStep = 2;
                    }
                }
                if (m_subStep == 2) {
                    if (hasMask(m_newKinds, 1 << type))
                        placeTmcSigns(type, view);
                    else
                        m_subStep = 3;
                }
                if (m_subStep == 3)
                    redraw(type);
            } else {
                m_subStep = 3;
            }
        }
        if (type == 10) {
            if (m_visibleKinds[10]) {
                if (m_subStep <= 1) {
                    if (hasInt(m_updatedKinds, 10)) {
                        if (updateNames(10, view))
                            m_subStep = 1;
                        else
                            isFinished = 0;
                    } else {
                        m_subStep = 2;
                    }
                }
                if (m_subStep == 2) {
                    if (hasInt(m_newKinds, 10))
                        placeManeuvers(view);
                    else
                        m_subStep = 3;
                }
                if (m_subStep == 3)
                    redraw(10);
            } else {
                m_subStep = 3;
            }
        } else if (type == 9) {
            if (m_visibleKinds[9]) {
                if (m_subStep <= 1) {
                    if (hasInt(m_updatedKinds, 9)) {
                        if (updateNames(9, view)) {
                            if (!m_isJustRotated || m_newFlags.m_hasTargets)
                                releaseHidden(9);
                            m_subStep = 1;
                        } else {
                            isFinished = 0;
                        }
                    } else {
                        m_subStep = 2;
                    }
                }
                if (m_subStep == 2) {
                    if (hasInt(m_newKinds, 9))
                        placeTargets(view);
                    else
                        m_subStep = 3;
                }
                if (m_subStep == 3)
                    redraw(9);
            } else {
                m_subStep = 3;
            }
        } else if (type == 8) {
            if (!m_subStep) {
                if (!m_tiles->m_count) {
                    releaseHidden(m_names[4]);
                    releaseHidden(m_names[2]);
                    releaseHidden(m_names[3]);
                    releaseHidden(m_names[5]);
                    releaseHidden(m_names[7]);
                } else {
                    m_subStep = 1;
                }
            }
            if (m_visibleKinds[8]) {
                if (m_subStep == 1 || m_subStep == 2) {
                    if (hasInt(m_updatedKinds, 8)) {
                        m_names[11].beginUpdate();
                        m_names[12].beginUpdate();
                        m_names[4].beginUpdate();
                        m_names[2].beginUpdate();
                        m_names[3].beginUpdate();
                        m_names[5].beginUpdate();
                        m_names[7].beginUpdate();
                    }
                    if (m_newFlags.m_hasPresorted) {
                        if (hasInt(m_updatedKinds, 8)) {
                            if (!updateNames(11, view) || !updateNames(12, view) || !updateNames(4, view) || !updateNames(2, view) ||
                                !updateNames(3, view) || !updateNames(5, view) || !updateNames(7, view))
                                return 0;
                        }
                        isFinished = placePresorted(view);
                    } else if (hasInt(m_updatedKinds, 8)) {
                        if (!updateNames(11, view) || !updateNames(12, view) || !updateNames(4, view) || !updateNames(2, view) ||
                            !updateNames(3, view) || !updateNames(5, view) || !updateNames(7, view))
                            return 0;
                    }
                    if (!m_isJustRotated || m_newFlags.m_hasPresorted) {
                        releaseHidden(m_names[11]);
                        releaseHidden(m_names[12]);
                        releaseHidden(m_names[4]);
                        releaseHidden(m_names[2]);
                        releaseHidden(m_names[3]);
                        releaseHidden(m_names[5]);
                        releaseHidden(m_names[7]);
                    }
                    m_subStep = 2;
                }
                if (m_subStep == 3) {
                    redraw(11);
                    redraw(12);
                    redraw(2);
                    redraw(3);
                    redraw(4);
                    redraw(5);
                    redraw(7);
                }
            } else {
                m_subStep = 3;
            }
        }
    }
    if (trace.isEnabled(8))
        trace.info(s_099fee08, mapTestTimers.stopMilliseconds(s_099fecdc) / 1000.0);
    return isFinished;
}
