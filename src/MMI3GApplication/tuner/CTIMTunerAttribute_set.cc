/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CTIMTunerPresCtrlImpl.h"

int CTIMRecordTimerAttribute::setHour(int id, int hour)
{
    int changed = setByte(m_hours, id, hour);
    if (!m_valid.isSet(id * m_columns) && changed)
        m_valid.set(id * m_columns);
    return changed;
}

int CTIMRecordTimerAttribute::setActive(int id, int active)
{
    int changed = setByte(m_active, id, (unsigned char)active);
    if (!m_valid.isSet(id * m_columns + 2) && changed)
        m_valid.set(id * m_columns + 2);
    return changed;
}

int CTIMLoggingAttribute::setLevel(int level)
{
    int changed = m_value.set((unsigned char)level);
    if (!m_valid.isSet(0) && changed)
        m_valid.set(0);
    return changed;
}
