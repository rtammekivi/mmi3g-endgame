/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: abs=0x0 __fpscr_values=0x09a61230 */
#include "CGGRTile.h"

void CGGRTile::updateLevel(SGGRDrawContext &context)
{
    context.m_scaledLevel = 0;
    if (context.isSimplified()) {
        CGGRTransform transform = *context.m_view * m_transform;
        CGGRScale scale(1.0 / transform.scale());
        context.m_scaledLevel = (int)(context.m_level * scale.value());
        if (context.m_scaledLevel < 0)
            context.m_scaledLevel = -context.m_scaledLevel;
        if (m_shownLevel != context.m_scaledLevel)
            m_shownLevel = context.m_scaledLevel;
        else
            context.m_scaledLevel = 0;
    }
    context.m_176[0] = -context.m_scaledLevel;
    context.graphics()->setLevel(context.isSimplified() ? m_shownLevel : 0);
}
