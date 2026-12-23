/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CTIMTunerPresCtrlImpl.h"

void CTIMTunerPresCtrl::updateDateTime()
{
    if (m_carKombi && m_device->isConnected() == 1) {
        int dateValidity = m_carKombi->getDateValidity();
        const CCarKombiDate &date = m_carKombi->getDate();
        int timeValidity = m_carKombi->getTimeValidity();
        const CCarKombiTime &time = m_carKombi->getTime();
        if (dateValidity != 2)
            return;
        if (timeValidity != 2)
            return;
        int timeChanged = 0;
        if (m_minute != time.m_minute || m_hour != time.m_hour)
            timeChanged = 1;
        int dateChanged = 0;
        if (m_day != date.m_day || m_month != date.m_month || m_year != date.m_year)
            dateChanged = 1;
        if (m_dateTimePending == 1 || (timeChanged == 1 && dateChanged == 1) || (timeChanged == 1 && time.m_minute != 0)
            || (dateChanged == 1 && time.m_minute != 59)) {
            CTIMDateTimeAttribute &attribute = m_device->getDateTime();
            m_dateTimePending = 0;
            m_second = time.m_second;
            m_minute = time.m_minute;
            m_hour = time.m_hour;
            m_day = date.m_day;
            m_month = date.m_month;
            m_year = date.m_year;
            attribute.setSecond(m_second);
            attribute.setMinute(m_minute);
            attribute.setHour(m_hour);
            attribute.setDay(m_day);
            attribute.setMonth(m_month);
            attribute.setYear(m_year + 2000);
            int sent = 1;
            sent &= attribute.send(0, -1);
        }
    }
}
