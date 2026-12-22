/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: __udivsi3_i4=0x0804a33c */
#include "CGAMFMTunerDevCtrl.h"

void CTunerProperties::updateLastFrequencies()
{
    if (m_devCtrl->m_config.isDirectControl() && m_devCtrl->m_config.isHDTunerEnabled()) {
        CTunerLastSituationFunction *lastSituation = m_devCtrl->m_device->getATHDLastSituation();
        STunerFrequencies &frequencies = m_frequencies;
        frequencies.m_sw = lastSituation->m_frequencySW.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_lw = lastSituation->m_frequencyLW.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_am = lastSituation->m_frequencyAM.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_fm = lastSituation->m_frequencyFM.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
    } else {
        CTunerLastSituationFunction *lastSituation = m_devCtrl->m_device->getATLastSituation();
        STunerFrequencies &frequencies = m_frequencies;
        frequencies.m_sw = lastSituation->m_frequencySW.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_lw = lastSituation->m_frequencyLW.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_am = lastSituation->m_frequencyAM.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
        frequencies.m_fm = lastSituation->m_frequencyFM.getValue() / m_devCtrl->m_config.getLastSituationDivisor();
    }
}
