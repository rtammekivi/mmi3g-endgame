/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-follow-jumps -fno-cse-skip-blocks -fno-gcse -fno-optimize-sibling-calls */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameIcon.h"

void CGMapNameIcon::release(CGMapNameDrawContext *context)
{
    if (m_target.image()) {
        if (!m_target.isFace()) {
            m_target.release(context);
        } else if (m_style) {
            m_target.release(context);
            m_style->releaseTexture(context, container() != 0);
        }
    }
}
