/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGyroKalman.h"
#include "CSensorPhalanx.h"

int getSensorTime(const CSensorPhalanx *phalanx) __asm__("FUN_0937622e");

void CGyroKalman::addOdometer(int longitude, int latitude, short, int isReverse)
{
    enum { Running = 2, MinimumAngle = 300 };

    m_1068[0] = 0;
    if (m_state == Running) {
        if (isReverse == 1)
            m_1176 = getSensorTime(sensorPhalanx());
        if (m_travelled > 30.0f && !(m_692 < 3.0f) && (unsigned short)(m_angle - m_686) > MinimumAngle) {
            addPosition(longitude, latitude);
        } else {
            m_1068[1] = latitude;
            m_1068[2] = longitude;
            m_1068[0] = isReverse ? 1 : 2;
        }
    }
}
