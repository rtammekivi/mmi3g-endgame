/* asmtree-syms: _ZN6UbxMsgD2Ev=0x0807d040 _ZN13UbxNavTIMEUTCC1EPKhi=0x0807d34c _ZN13UbxNavTIMEUTCD1Ev=0x0807fa18 _ZTV13UbxNavTIMEUTC=0x08095bd8 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fno-inline -funswitch-loops */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GpsNormalizer.h"
#include "UbxMessage.h"
#include "navutil.h"

void GpsNormalizer::navTimeutc(const UbxFrame *f0)
{
    UbxNavTIMEUTC m(f0->payload, f0->len);
    setTime(19, getLong(m.m_data));
    m_data.m_x1c = getU16(m.m_data + 12);
    m_data.m_x1e = m.m_data[14];
    m_data.m_x20 = m.m_data[15];
    m_data.m_hour = m.m_data[16];
    m_data.m_minute = m.m_data[17];
    m_data.m_second = m.m_data[18];
    if (m_data.m_x8 == 0) {
        if ((m.m_data[19] >> 1 & 1) && (m.m_data[19] & 1))
            m_data.m_x8 = 1;
    }
    if (m_data.m_x8 != 0) {
        bool utc = m.m_data[19] >> 2 & 1;
        if (!utc) {
            m_data.m_second -= 14;
            if (m_data.m_second < 0) {
                m_data.m_second += 60;
                m_data.m_minute -= 1;
                if (m_data.m_minute < 0) {
                    m_data.m_minute += 60;
                    m_data.m_hour -= 1;
                    if (m_data.m_hour < 0) {
                        m_data.m_hour += 24;
                        m_data.m_x20--;
                        if (m_data.m_x20 <= 0) {
                            const char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
                            m_data.m_x20 += days[(m_data.m_x1e + 10) % 12];
                            m_data.m_x1e--;
                            if (m_data.m_x1e == 2 && m_data.m_x1c % 4 == 0 &&
                                ((short)(m_data.m_x1c % 100) != 0 || (short)(m_data.m_x1c % 400) == 0))
                                m_data.m_x20++;
                            if (m_data.m_x1e <= 0) {
                                m_data.m_x1e += 12;
                                m_data.m_x1c--;
                            }
                        }
                    }
                }
            }
        }
    }
    m_flags |= 1;
}
