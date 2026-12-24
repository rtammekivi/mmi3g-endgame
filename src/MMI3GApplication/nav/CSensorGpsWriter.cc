/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CSensorPhalanx.h"

class CSensorGpsWriter {
public:
    void write(const CSensorGpsData *data, CSensorGpsRecord *record) __asm__("FUN_09380c08");

private:
    int m_0[4];
    int m_isValid;
    int m_20[2];
    int m_needsPosition;
    int m_32[106];
    CSensorWheel *m_wheel;
};

static inline void clear(CSensorGpsRecord *record)
{
    record->m_0 = 1;
    record->m_hour = 0;
    record->m_minute = 0;
    record->m_second = 0;
    record->m_hundredths = 0;
    record->m_day = 1;
    record->m_month = 1;
    record->m_year = 0;
    record->m_latitude = 0;
    record->m_longitude = 0;
    record->m_height = 0;
    record->m_altitude = 0;
    record->m_24 = 0;
    record->m_heading = 0;
    record->m_speed = 0;
    record->m_30 = -1;
    record->m_32 = -2;
    record->m_36 = -1;
    record->m_40 = 0;
    record->m_positionError = 0;
    record->m_heightError = 0;
    record->m_timeError = 0;
    record->m_status = 0;
    record->m_fix = 0;
}

void CSensorGpsWriter::write(const CSensorGpsData *data, CSensorGpsRecord *record)
{
    clear(record);
    record->m_time = data->m_time;
    if (!m_isValid)
        return;
    switch (data->m_fix) {
    case 3:
        record->m_height = data->m_height;
        record->m_altitude = data->m_altitude;
    case 2:
        record->m_longitude = data->m_longitude * 6 / 10;
        record->m_latitude = data->m_latitude * 6 / 10;
        record->m_speed = data->m_speed * 100 / 1852;
        record->m_24 = 0;
        record->m_positionError = data->m_timeError;
        record->m_heightError = data->m_positionError;
        record->m_timeError = data->m_heightError;
        record->m_heading = data->m_heading;
        break;
    }
    record->m_time = data->m_time;
    record->m_52 = m_wheel->count(0);
    record->m_hundredths = data->m_millisecond / 10;
    record->m_second = data->m_second;
    record->m_minute = data->m_minute;
    record->m_hour = data->m_hour;
    record->m_day = data->m_day;
    record->m_month = data->m_month;
    record->m_year = (char)data->m_year + '0';
    record->m_36 = data->m_quality;
    record->m_40 = data->m_46;
    record->m_status = 16;
    switch (data->m_fix) {
    case 1:
        record->m_fix = 1;
        break;
    case 2:
        record->m_fix = 2;
        break;
    case 3:
        record->m_fix = 3;
        break;
    case 4:
        record->m_fix = 4;
        break;
    default:
        record->m_fix = 0;
        break;
    }
    if (m_needsPosition && (data->m_longitude == 0 || data->m_latitude == 0))
        record->m_status = 0;
}
