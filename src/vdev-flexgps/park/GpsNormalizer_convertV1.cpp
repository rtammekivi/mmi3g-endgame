#include <string.h>
#include "navlibs.h"

namespace Sensors {

struct GpsDataV1 {
    short m_version;
    short m_x2;
    int m_x0;
    int m_x8;
    int m_x4;
    int m_status;
    short m_timeQuality;
    short m_x1c;
    short m_x1e;
    short m_x20;
    short m_hour;
    short m_minute;
    short m_second;
    short m_msec;
    short m_x2a;
    short m_x2c;
    short m_x2e;
    int m_x30;
    int m_x34;
    int m_x38;
    int m_x3c;
    int m_x40;
    int m_x44;
    short m_x48;
    short m_x4a;
    short m_x4c;
    short m_x4e;
    short m_x50;
    short m_resValid;
    int m_satCount;
    int m_residual[16];
    int m_resMode;
    int m_resMax;
};

typedef char checkV1[sizeof(GpsDataV1) == 156 ? 1 : -1];
typedef char checkData[sizeof(GpsData) == 0x1b0 ? 1 : -1];

int convertV1(const GpsDataV1 *src, GpsData *dst)
{
    if (src->m_version == 1 && src->m_x2 >= 0) {
        memset(dst, 0, sizeof *dst);
        dst->m_x0 = src->m_x0;
        dst->m_timeQuality = src->m_timeQuality;
        dst->m_x8 = src->m_x8;
        dst->m_x4 = src->m_x4;
        dst->m_status = src->m_status;
        dst->m_x1c = src->m_x1c;
        dst->m_x1e = src->m_x1e;
        dst->m_x20 = src->m_x20;
        dst->m_hour = src->m_hour;
        dst->m_minute = src->m_minute;
        dst->m_second = src->m_second;
        dst->m_msec = src->m_msec;
        dst->m_x2a = src->m_x2a;
        dst->m_x2c = src->m_x2c;
        dst->m_x2e = src->m_x2e;
        dst->m_x30 = src->m_x30;
        dst->m_x34 = src->m_x34;
        dst->m_x38 = src->m_x38;
        dst->m_x3c = src->m_x3c;
        dst->m_x40 = src->m_x40;
        dst->m_x44 = src->m_x44;
        dst->m_x48 = src->m_x48;
        dst->m_x4a = src->m_x4a;
        dst->m_x4c = src->m_x4c;
        dst->m_x4e = src->m_x4e;
        dst->m_x50 = src->m_x50;
        dst->m_resValid = src->m_resValid;
        dst->m_satCount = src->m_satCount;
        dst->m_resMode = src->m_resMode;
        dst->m_resMax = src->m_resMax;
        memcpy(dst->m_residual, src->m_residual, sizeof dst->m_residual);
        return 1;
    }
    return 0;
}

}
