/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __udivsi3_i4=0x0804a33c */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

int CEngineeringAccessPresCtrlAmFmRadio::frequencyFactor(unsigned frequency, int band)
{
    if (mSPHAMFMTunerProxyPtr) {
        const CHBList<CAmFmTunerInfo> &tuners = mSPHAMFMTunerProxyPtr->getTuners(m_60);
        int digits = band == 1 ? 3 : 1;
        for (int i = 0; i < tuners.count(); ++i) {
            const CAmFmTunerInfo &info = tuners[i];
            int factor = 1;
            if (info.m_step != 0 && info.m_band == band) {
                for (int k = 1; k <= digits; ++k) {
                    unsigned scaled = frequency * factor;
                    if (info.m_minimum <= scaled && info.m_maximum >= scaled && (scaled - info.m_minimum) % info.m_step == 0)
                        return factor;
                    factor *= 10;
                }
            }
        }
    }
    return 0;
}
