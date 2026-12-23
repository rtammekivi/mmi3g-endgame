/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/gps -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "CGpsReceiver.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

struct SSavedSolution {
    short m_format;
    short m_size;
    int m_version;
    int m_fixMode;
    int m_receiver;
    int m_antenna;
    short m_lastMessage;
    short m_date[3];
    short m_time[4];
    short m_visibleAmount;
    short m_satelliteAmount;
    short m_heightAccuracy;
    int m_latitude;
    int m_longitude;
    int m_altitude;
    int m_geoidSeparation;
    int m_speed;
    int m_speedAccuracy;
    short m_course;
    short m_courseAccuracy;
    short m_horizontalDilution;
    short m_verticalDilution;
    short m_positionDilution;
    short m_hasResiduals;
    int m_amount;
    int m_residuals[16];
    int m_residualSum;
    int m_residualMaximum;
};

int restoreSolution(const SSavedSolution *saved, SGpsSolution *solution) __asm__("FUN_08e7bbc0");
int restoreSolution(const SSavedSolution *saved, SGpsSolution *solution)
{
    if (saved->m_format == 1 && saved->m_size >= 0) {
        memset(solution, 0, sizeof(*solution));
        solution->m_version = saved->m_version;
        solution->m_fixMode = saved->m_fixMode;
        solution->m_receiver = saved->m_receiver;
        solution->m_antenna = saved->m_antenna;
        solution->m_lastMessage = saved->m_lastMessage;
        solution->m_year = saved->m_date[0];
        solution->m_month = saved->m_date[1];
        solution->m_day = saved->m_date[2];
        solution->m_hours = saved->m_time[0];
        solution->m_minutes = saved->m_time[1];
        solution->m_seconds = saved->m_time[2];
        solution->m_milliseconds = saved->m_time[3];
        solution->m_visibleAmount = saved->m_visibleAmount;
        solution->m_satelliteAmount = saved->m_satelliteAmount;
        solution->m_heightAccuracy = saved->m_heightAccuracy;
        solution->m_latitude = saved->m_latitude;
        solution->m_longitude = saved->m_longitude;
        solution->m_altitude = saved->m_altitude;
        solution->m_geoidSeparation = saved->m_geoidSeparation;
        solution->m_speed = saved->m_speed;
        solution->m_speedAccuracy = saved->m_speedAccuracy;
        solution->m_course = saved->m_course;
        solution->m_courseAccuracy = saved->m_courseAccuracy;
        solution->m_horizontalDilution = saved->m_horizontalDilution;
        solution->m_verticalDilution = saved->m_verticalDilution;
        solution->m_positionDilution = saved->m_positionDilution;
        solution->m_hasResiduals = saved->m_hasResiduals;
        solution->m_amount = saved->m_amount;
        solution->m_residualSum = saved->m_residualSum;
        solution->m_residualMaximum = saved->m_residualMaximum;
        memcpy(solution->m_residuals, saved->m_residuals, sizeof(solution->m_residuals));
        return 1;
    }
    return 0;
}
