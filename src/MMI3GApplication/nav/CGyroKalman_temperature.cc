/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGyroKalman.h"

extern short isBiasCompensated __asm__("d_09a5f9fe");

void CGyroKalman::setTemperature(short temperature)
{
    if (temperature) {
        if (m_bias.setTemperature(temperature) && m_isStanding && m_bias.isValid()) {
            if (m_isSwitchRequested) {
                if (isBiasCompensated)
                    m_gyroOffset = m_bias.bias();
            } else if (isBiasCompensated && m_bias.isInRange()) {
                if (!m_isStanding) {
                    m_gyroOffset = m_bias.bias();
                    m_isBiasUsed = 1;
                } else {
                    addOffset(m_bias.bias(), m_bias.biasVariance(), 1);
                }
            }
        }
        m_isSwitchRequested = 0;
    }
}
