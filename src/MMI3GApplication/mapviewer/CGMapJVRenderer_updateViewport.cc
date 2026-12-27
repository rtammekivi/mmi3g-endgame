/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

static inline CScreenRect makeRect(const CScreenPoint &p, const CScreenSize &s) { return CScreenRect(p, s); }

static inline unsigned isAny(const CGMapIconTable &t) { return t.isFilled() ? 1 : 0; }
static inline int isAnyI(const CGMapIconTable &t) { return t.isFilled() != 0; }
static inline bool isAnyB(const CGMapIconTable &t) { return t.isFilled(); }
static inline bool isAnyBB(const CGMapIconTable &t) { bool r = t.isFilled(); return r; }
static inline unsigned isAnyU(const CGMapIconTable &t) { unsigned r = 0; if (t.isFilled()) r = 1; return r; }
static inline unsigned isAnyL(const CGMapIconTable &t) { unsigned r = t.isFilled(); if (r) r = 1; return r; }
static inline unsigned styleState(const CGMapIconTable &icons)
{
    if (icons.isFilled())
        return 1;
    return 0;
}

void CGMapJVRenderer::updateViewport()
{
    m_styles.update(styleState(m_icons));
    CScreenRect viewport(CScreenPoint(0, 0), CScreenSize(1, 1));
    m_styles.getViewport(&viewport);
    if (m_x != CoordinateNotSet && m_y != CoordinateNotSet)
        viewport.setPosition(CScreenPoint(m_x, m_y));
    if (viewport != m_viewport) {
        m_viewport = viewport;
        m_size = m_viewport.size();
        if (m_window.isValid()) {
            if (m_viewport.size().isEmpty())
                hbAssertFailed(315, s_rendererFile);
            setViewport(m_window, m_viewport);
        }
    }
}
