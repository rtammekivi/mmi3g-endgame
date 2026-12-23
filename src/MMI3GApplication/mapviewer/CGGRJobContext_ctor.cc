/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGGRTransformC1Ev=0x08d59844 _ZN9CGGRColorC1Ev=0x08cf92cc _ZN14SGGRJobContextC1EP17CGMapRenderTargetPK12CGGRStopFlagPKiffPK16SGGRJobTransformS9_S9_iiiiiPK13SGGRJobTargeti=0x092efdf8 */
#include "CGGRJobContext.h"

SGGRJobContext::SGGRJobContext(CGMapRenderTarget *target, const CGGRStopFlag *isStopped, const int *device, float scale, float longest, const SGGRJobTransform *const transform, const SGGRJobTransform *const view, const SGGRJobTransform *const screen, const int graphics, int flags, int kind, int level, int width, const SGGRJobTarget *owner, int features)
    : m_target(target), m_isStopped(isStopped), m_view(transform), m_screen(view), m_projection(screen), m_device(device), m_isSmooth(0), m_isBlended(0),
      m_textureKind(0), m_capWidth(0), m_direction(0), m_scale(scale), m_graphics(graphics), m_flags(flags), m_isRounded(0), m_kind(kind),
      m_scaledLevel(0), m_176(0), m_level(level), m_width(width), m_isPatterned(0), m_owner(owner), m_lineWidth(0), m_isMitered(0), m_changes(0),
      m_pass(0), m_longest(longest), m_features(features)
{
    m_scales[0] = m_scales[1] = m_capScales[0] = m_capScales[1] = 0;
}
