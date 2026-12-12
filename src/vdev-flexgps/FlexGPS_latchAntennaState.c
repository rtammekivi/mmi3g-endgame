#include "flexgps.h"

const char *FlexGPS_AntStateName(unsigned int state)
{
    switch (state) {
    case GPS_ANTSTATUS_INIT:
        return "GPS_ANTSTATUS_INIT";
    case GPS_ANTSTATUS_DONTKNOW:
        return "GPS_ANTSTATUS_DONTKNOW";
    case GPS_ANTSTATUS_OK:
        return "GPS_ANTSTATUS_OK";
    case GPS_ANTSTATUS_SHORT:
        return "GPS_ANTSTATUS_SHORT";
    case GPS_ANTSTATUS_OPEN:
        return "GPS_ANTSTATUS_OPEN";
    }
    return "UNKNOWN_STATE";
}

int FlexGPS_latchAntennaState(unsigned int state)
{
    if (g_FlexGPS.antState != state) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Antenna state change: '%s' (%d) to '%s' (%d)\n",
                  "FlexGPS_latchAntennaState", FlexGPS_AntStateName(g_FlexGPS.antState), g_FlexGPS.antState,
                  FlexGPS_AntStateName(state), state);
        g_FlexGPS.antState = state;
    }
    return g_FlexGPS.antState;
}
