/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CAMFMTunerFblock.h"

int CSeekThresholdFunction::setFmFieldStrength(int tuner, unsigned char value)
{
    int changed = setByte(m_fmFieldStrength, tuner, value);
    if (!m_changes.isSet(tuner * m_width) && changed)
        m_changes.set(tuner * m_width);
    return changed;
}
