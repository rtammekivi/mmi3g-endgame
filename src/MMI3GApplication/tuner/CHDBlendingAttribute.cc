/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CAMFMTunerPresCtrl.h"

int CHDBlendingAttribute::setAm(unsigned char threshold)
{
    int changed = m_amThreshold.set(threshold);
    if (changed) {
        m_changed.set(4);
        m_changed.set(9);
    }
    return changed;
}
