/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 memcpy=0x08049910 __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CG3dJVScene.h"
#include "CGManeuverTile.h"

enum { StillMode = 1, AnimatedMode = 2, AnimatedStyle = 2 };

void CGMapJVRenderer::setTile(CG3dJVScene *scene, const CGManeuverTile *tile, unsigned short id)
{
    int isNewScene = scene != m_scene;
    if (!isNewScene && tile == m_tile && m_tileId == id)
        return;
    m_scene = scene;
    m_tile = tile;
    m_tileId = id;
    int mode = StillMode;
    CGMapManeuverState state;
    if (scene && scene->isNextManeuver(id) && m_styles.animation())
        mode = AnimatedMode;
    if (m_tile && m_scene) {
        int street = m_tile->streetOf(m_tile->findManeuver(m_tileId));
        if (street < m_tile->m_streetAmount) {
            state.m_laneAmount = m_scene->laneAmount(m_tileId);
            if (!state.m_laneAmount)
                state.m_laneAmount = m_tile->laneAmount(street, m_tile->street(street).isLink());
        }
    }
    int icon = 0;
    int distance = 0;
    CScreenRect viewport;
    m_styles.getViewport(&viewport);
    layout(m_context, m_iconContext, m_size, viewport, state, 0, &icon, &distance);
    CGMapJVTransformation transformation;
    unsigned short duration = m_styles.animationDuration((unsigned short)state.m_laneAmount, (unsigned short)distance, 1, 1);
    transformation.m_angleX = 0.0f;
    if (m_scene)
        m_styles.getTransformation(&transformation, duration, m_scene->m_type, mode);
    if (mode == AnimatedMode && m_mode != AnimatedMode && m_isVisible
        && (!isNewScene && m_window.isValid()) && m_styles.animation() == AnimatedStyle
        && transformation != m_transformation) {
        m_animation.start(m_transformation, transformation, m_styles.animationTime());
        if (m_animation.animate(&m_transformation)) {
            m_isAnimated = 1;
            m_timer.start(m_styles.animationInterval(), 1);
        }
    } else {
        m_transformation = transformation;
        m_isAnimated = 0;
        m_timer.stop();
    }
    m_mode = mode;
    redrawIfVisible();
}
