/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

float pitchOf(const CG3DCamera *camera) __asm__("FUN_09334eda");

float CG3DRenderer::tilt(const CG3DCamera *camera) const
{
    float tilt = 0.0f;
    if (!m_isPerspective)
        tilt = pitchOf(camera);
    return tilt;
}
