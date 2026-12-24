/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/gps */
#pragma interface
#include "CGpsReceiver.h"

struct SSensorTelegram {
    int m_kind;
};

struct SWheelTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
    short m_10;
    short m_12;
    short m_14;
    short m_16;
};

struct SGyroTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
    short m_10;
};

struct SOdometerTelegram {
    int m_kind;
    short m_4;
    short m_6;
    int m_8;
    short m_12;
};

struct STextTelegram {
    int m_kind;
    short m_4;
};

struct SMotionTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
    short m_10;
    int m_12;
};

struct SClockTelegram {
    int m_kind;
    short m_4;
    short m_6;
    int m_8;
};

struct SMessageTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
};

struct STemperatureTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
};

struct SRecordTelegram {
    int m_kind;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    short m_28;
    short m_30;
    short m_32;
    short m_34;
    int m_36;
    int m_40;
    int m_44;
    short m_48;
    short m_50;
    short m_52;
    short m_54;
    short m_56;
    short m_58;
};

struct SSampleTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
    short m_10;
    short m_12;
    short m_14;
    short m_16;
    short m_18;
    short m_20;
};

struct SFixTelegram {
    int m_kind;
    int m_4;
    int m_8;
    int m_12;
    short m_16;
    short m_18;
};

struct SDirectionTelegram {
    int m_kind;
    short m_4;
    short m_6;
    short m_8;
    short m_10;
    int m_12;
    int m_16;
    int m_20;
};

struct SSolutionTelegram {
    int m_kind;
    SGpsSolution m_solution;
};

struct SSavedSolutionTelegram {
    int m_kind;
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

void swapShort(short *value) __asm__("FUN_08e7d100");
void swapInt(int *value) __asm__("FUN_08e7d124");
void swapSensorTelegram(SSensorTelegram *telegram) __asm__("FUN_093836ac");

void swapSensorTelegram(SSensorTelegram *telegram)
{
    enum { SatelliteCount = 16 };

    switch (telegram->m_kind) {
    case 4:
    case 8:
    {
        STextTelegram *data = (STextTelegram *)telegram;
        swapShort(&data->m_4);
        break;
    }
    case 1:
    case 6:
    {
        SWheelTelegram *data = (SWheelTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_8);
        swapShort(&data->m_10);
        swapShort(&data->m_12);
        swapShort(&data->m_14);
        swapShort(&data->m_6);
        swapShort(&data->m_16);
        break;
    }
    case 2:
    case 7:
    {
        SGyroTelegram *data = (SGyroTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_10);
        swapShort(&data->m_8);
        swapShort(&data->m_6);
        break;
    }
    case 3:
    case 33:
    {
        SOdometerTelegram *data = (SOdometerTelegram *)telegram;
        swapShort(&data->m_4);
        swapInt(&data->m_8);
        swapShort(&data->m_12);
        swapShort(&data->m_6);
        break;
    }
    case 21:
    case 31:
    {
        SMessageTelegram *data = (SMessageTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_8);
        break;
    }
    case 20:
    {
        SClockTelegram *data = (SClockTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_6);
        swapInt(&data->m_8);
        break;
    }
    case 22:
    case 32:
    {
        STemperatureTelegram *data = (STemperatureTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_8);
        swapShort(&data->m_6);
        break;
    }
    case 23:
    {
        SSolutionTelegram *data = (SSolutionTelegram *)telegram;
        swapInt(&data->m_solution.m_version);
        swapInt(&data->m_solution.m_quality);
        swapInt(&data->m_solution.m_fixMode);
        swapInt(&data->m_solution.m_quality);
        swapInt(&data->m_solution.m_antenna);
        swapShort(&data->m_solution.m_lastMessage);
        swapInt(&data->m_solution.m_time);
        swapShort(&data->m_solution.m_year);
        swapShort(&data->m_solution.m_month);
        swapShort(&data->m_solution.m_day);
        swapShort(&data->m_solution.m_hours);
        swapShort(&data->m_solution.m_minutes);
        swapShort(&data->m_solution.m_seconds);
        swapShort(&data->m_solution.m_milliseconds);
        swapShort(&data->m_solution.m_visibleAmount);
        swapShort(&data->m_solution.m_satelliteAmount);
        swapShort(&data->m_solution.m_heightAccuracy);
        swapInt(&data->m_solution.m_latitude);
        swapInt(&data->m_solution.m_longitude);
        swapInt(&data->m_solution.m_altitude);
        swapInt(&data->m_solution.m_geoidSeparation);
        swapInt(&data->m_solution.m_speed);
        swapInt(&data->m_solution.m_speedAccuracy);
        swapShort(&data->m_solution.m_course);
        swapShort(&data->m_solution.m_courseAccuracy);
        swapShort(&data->m_solution.m_horizontalDilution);
        swapShort(&data->m_solution.m_verticalDilution);
        swapShort(&data->m_solution.m_positionDilution);
        swapInt(&data->m_solution.m_signal);
        swapShort(&data->m_solution.m_hasSatellites);
        for (int i = 0; i < SatelliteCount; i++) {
            swapShort(&data->m_solution.m_satellites[i]);
            swapShort(&data->m_solution.m_elevations[i]);
            swapShort(&data->m_solution.m_azimuths[i]);
            swapShort(&data->m_solution.m_signals[i]);
            swapInt((int *)&data->m_solution.m_averages[i]);
            swapInt(&data->m_solution.m_residuals[i]);
        }
        swapShort(&data->m_solution.m_hasResiduals);
        swapInt(&data->m_solution.m_amount);
        swapInt(&data->m_solution.m_residualSum);
        swapInt(&data->m_solution.m_residualMaximum);
        swapShort(&data->m_solution.m_hasErrors);
        swapInt(&data->m_solution.m_errors[0]);
        swapInt(&data->m_solution.m_errors[1]);
        swapInt(&data->m_solution.m_errors[2]);
        swapShort(&data->m_solution.m_hasAccuracy);
        swapInt(&data->m_solution.m_horizontalAccuracy);
        swapInt(&data->m_solution.m_verticalAccuracy);
        break;
    }
    case 28:
    {
        SSavedSolutionTelegram *data = (SSavedSolutionTelegram *)telegram;
        swapShort(&data->m_format);
        swapShort(&data->m_size);
        swapInt(&data->m_version);
        swapInt(&data->m_fixMode);
        swapInt(&data->m_receiver);
        swapInt(&data->m_antenna);
        swapShort(&data->m_lastMessage);
        swapShort(&data->m_date[0]);
        swapShort(&data->m_date[1]);
        swapShort(&data->m_date[2]);
        swapShort(&data->m_time[0]);
        swapShort(&data->m_time[1]);
        swapShort(&data->m_time[2]);
        swapShort(&data->m_time[3]);
        swapShort(&data->m_visibleAmount);
        swapShort(&data->m_satelliteAmount);
        swapShort(&data->m_heightAccuracy);
        swapInt(&data->m_latitude);
        swapInt(&data->m_longitude);
        swapInt(&data->m_altitude);
        swapInt(&data->m_geoidSeparation);
        swapInt(&data->m_speed);
        swapInt(&data->m_speedAccuracy);
        swapShort(&data->m_course);
        swapShort(&data->m_courseAccuracy);
        swapShort(&data->m_horizontalDilution);
        swapShort(&data->m_verticalDilution);
        swapShort(&data->m_positionDilution);
        swapShort(&data->m_hasResiduals);
        swapInt(&data->m_amount);
        swapInt(&data->m_residualSum);
        swapInt(&data->m_residualMaximum);
        for (int i = 0; i < SatelliteCount; i++)
            swapInt(&data->m_residuals[i]);
        break;
    }
    case 24:
    {
        SRecordTelegram *data = (SRecordTelegram *)telegram;
        swapInt(&data->m_12);
        swapInt(&data->m_16);
        swapInt(&data->m_20);
        swapInt(&data->m_24);
        swapShort(&data->m_28);
        swapShort(&data->m_30);
        swapShort(&data->m_32);
        swapShort(&data->m_34);
        swapInt(&data->m_36);
        swapInt(&data->m_40);
        swapInt(&data->m_44);
        swapShort(&data->m_48);
        swapShort(&data->m_50);
        swapShort(&data->m_52);
        swapShort(&data->m_56);
        swapShort(&data->m_58);
        break;
    }
    case 25:
    {
        SSampleTelegram *data = (SSampleTelegram *)telegram;
        swapShort(&data->m_18);
        swapShort(&data->m_16);
        swapShort(&data->m_6);
        swapShort(&data->m_8);
        swapShort(&data->m_10);
        swapShort(&data->m_12);
        swapShort(&data->m_14);
        swapShort(&data->m_20);
        swapShort(&data->m_4);
        break;
    }
    case 26:
    {
        SFixTelegram *data = (SFixTelegram *)telegram;
        swapInt(&data->m_4);
        swapInt(&data->m_8);
        swapInt(&data->m_12);
        swapShort(&data->m_16);
        swapShort(&data->m_18);
        break;
    }
    case 27:
    {
        SDirectionTelegram *data = (SDirectionTelegram *)telegram;
        swapShort(&data->m_8);
        swapShort(&data->m_4);
        swapShort(&data->m_6);
        swapInt(&data->m_12);
        swapInt(&data->m_16);
        swapInt(&data->m_20);
        break;
    }
    case 9:
    {
        SMotionTelegram *data = (SMotionTelegram *)telegram;
        swapShort(&data->m_4);
        swapShort(&data->m_6);
        swapShort(&data->m_8);
        swapShort(&data->m_10);
        swapInt(&data->m_12);
        break;
    }
    default:
        break;
    }
}
