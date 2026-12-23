/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGRDrawContext.h"

void SGGRDrawContext::updateCapScale()
{
    CGGRValue width = isAntialiased() ? CGGRValue(m_capWidth - 1) : CGGRValue(m_capWidth);
    m_capScaleX = CGGRValue(m_scaleX.value() * width.value());
    m_capScaleY = CGGRValue(m_scaleY.value() * width.value());
}
