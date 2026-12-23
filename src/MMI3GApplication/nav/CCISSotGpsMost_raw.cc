/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __fpscr_values=0x09a61230 */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"

struct SRawData {
    int m_latitude;
    int m_longitude;
    int m_fix;
    int m_horizontal;
    int m_vertical;
    int m_precision;
    int m_speed;
    int m_course;
    int m_height;
    int m_day;
    int m_month;
    int m_year;
    int m_hour;
    int m_minute;
    int m_second;
    int m_tenths;
    int m_76;
    int m_visible;
    int m_used;
    int m_tracked;
    int m_altitude;
};

struct SRawDataMessage {
    int m_type;
    int m_id;
    int m_size;
    SRawData m_data;
};

extern const char s_rawData[] __asm__("s_09925828");
extern const char s_rawQueueFull[] __asm__("s_09925880");

void CCISSotGpsMost::sendRawData()
{
    if (!m_hasRawData)
        return;
    SRawDataMessage message;
    SRawData *const data = &message.m_data;
    memset(&message, 0, sizeof(message));
    message.m_id = SGpsMessage::RawData;
    data->m_tenths = m_raw.m_milliseconds / 10;
    data->m_second = m_raw.m_second;
    data->m_minute = m_raw.m_minute;
    data->m_hour = m_raw.m_hour;
    data->m_year = m_raw.m_year;
    data->m_month = m_raw.m_month;
    data->m_day = m_raw.m_day;
    data->m_horizontal = m_raw.m_precision;
    data->m_vertical = m_raw.m_horizontal;
    data->m_precision = m_raw.m_vertical;
    switch (m_raw.m_fix) {
    case 0:
        data->m_fix = 1;
        break;
    case 1:
        data->m_fix = 2;
        break;
    case 2:
        data->m_fix = 3;
        break;
    case 3:
        data->m_fix = 4;
        break;
    case 4:
        data->m_fix = 2;
        break;
    }
    int isDifferential = m_raw.m_mode == 2;
    int isEstimated = m_raw.m_mode == 4;
    if (isDifferential || isEstimated)
        data->m_fix = 5;
    if (m_raw.m_altitude >= 0)
        data->m_height = (m_raw.m_altitude + 250) / 500;
    else
        data->m_height = (m_raw.m_altitude - 250) / 500;
    if (m_raw.m_altitude >= 0)
        data->m_altitude = (m_raw.m_altitude + 5) / 10;
    else
        data->m_altitude = (m_raw.m_altitude - 5) / 10;
    data->m_speed = m_raw.m_speed * 36 / 100000;
    if (m_isStatic == 1)
        data->m_course = 255;
    else
        data->m_course = 255 - m_raw.m_course * 2560 / 36000;
    if (m_isStatic == 1) {
        data->m_longitude = 0x837a8b;
        data->m_latitude = 0x43b2218;
    } else {
        data->m_longitude = (int)(m_raw.m_longitude * 19.884107f * 6.0f / 10.0f);
        data->m_latitude = (int)(m_raw.m_latitude * 19.884107f * 6.0f / 10.0f);
    }
    data->m_visible = m_raw.m_visible;
    data->m_used = m_raw.m_used;
    data->m_tracked = m_raw.m_tracked;
    m_hasRawData = 0;
    if (m_isLogging)
        sotTrace(&sotDebug, s_rawData, data->m_longitude, data->m_latitude, data->m_course, data->m_altitude, data->m_visible, data->m_used, data->m_fix, data->m_hour, data->m_minute, data->m_second);
    if (CGpsRingQueue::instance()->put((SGpsMessage *)&message, sizeof(message), 0))
        sotTrace(&sotWarning, s_rawQueueFull);
}
