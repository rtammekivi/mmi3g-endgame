/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV10CWaveSetUp=0x0955919c _ZN10CWaveSetUpC1Ev=0x0854ebf4 */
#include "CWaveSetUp.h"

CWaveSetUp::CWaveSetUp()
    : m_index(0), m_repeatCount(0), m_pulsTime(0), m_pauseTime(0)
{
}

int CWaveSetUp::operator==(const CWaveSetUp &other) const
{
    bool equal = false;
    if (this != &other) {
        if (index() == other.index() && repeatCount() == other.repeatCount() && pulsTime() == other.pulsTime() &&
            pauseTime() == other.pauseTime())
            equal = true;
    } else {
        equal = true;
    }
    return equal;
}
