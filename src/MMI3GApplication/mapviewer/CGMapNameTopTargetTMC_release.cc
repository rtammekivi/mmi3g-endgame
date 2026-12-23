/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks -fno-gcse -fno-optimize-sibling-calls */
#define MAPNAME_FILE "s_09a005e0"
#include "CGMapNameTopTargetTMC.h"

void CGMapNameTopTargetTMC::release(CGMapNameDrawContext *context)
{
    if (m_target.image()) {
        if (!m_target.isFace()) {
            m_target.release(context);
        } else {
            if (m_type <= TypeTmc && m_style) {
                m_target.release(context);
                m_style->releaseImage(context, m_type == TypeTmcSmall);
            }
            if (m_type == TypeTopTarget && m_style) {
                m_target.release(context);
                ((CGMapTopTargetStyle *)m_style)->releaseImage(context);
            }
            if (m_type == TypeTmcMessage && m_style) {
                m_target.release(context);
                m_style->releaseImage(context, 0);
            }
        }
    }
}
