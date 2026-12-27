/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DGLModel.h"

SGModelVector CG3DGLModel::groundPosition(const SGModelVector &position, const SGModelVector &direction) const
{
    SGModelVector result;
    float factor = -position.m_z / direction.m_z;
    result.m_x = position.x() + factor * direction.x();
    result.m_y = position.y() + factor * direction.y();
    result.m_z = 0;
    return result;
}
