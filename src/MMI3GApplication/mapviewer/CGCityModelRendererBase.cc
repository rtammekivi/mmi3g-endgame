/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CGCityModelRendererBase.h"

int CGCityModelRendererBase::isUpdateNeeded()
{
    if (m_textures.isUpdateNeeded())
        return 1;
    CGCityModelLock lock(&m_semaphore);
    bool isIdle = m_containers.count() == 0;
    return !isIdle;
}

void CGCityModelRendererBase::setScale(const CGSceneryPoint &scale)
{
    if (!m_scale.isSame(scale, 0.0001f)) {
        m_scale = scale;
        for (int i = 0; i < tileCount(); i++)
            editableTile(i).setScale(scale);
    }
}
