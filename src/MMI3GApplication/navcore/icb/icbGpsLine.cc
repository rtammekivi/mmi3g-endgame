/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "icbMessages.h"

enum { GPS_UNKNOWN, GPS_OTHER = 3, GPS_200, GPS_400, GPS_360, GPS_10000, GPS_10100 };
enum { LINE_SIZE = 130, MAX_LENGTH = 125, RESET_WARM = 0, RESET_COLD = 2, GPS_PORT = 9 };

extern short s_gpsVersion __asm__("d_09a5bf10");
extern int s_resetTime __asm__("d_09a5bf14");
extern const char s_versionFailed[] __asm__("s_0989e0d4");
extern const char s_versionRead[] __asm__("s_0989e10c");
extern const char s_justDone[] __asm__("s_0989e138");
extern const char s_sendReset[] __asm__("s_0989e180");
extern const char s_updateRunning[] __asm__("s_0989e1ac");
extern const char s_lineTooLong[] __asm__("s_0989e1f8");
extern const char s_checksum[] __asm__("s_0989e1f0");
extern const char s_sendLine[] __asm__("s_0989e26c");

int triggerPort(int id) __asm__("FUN_08ea1dc4");
int triggerReset(int port, int value) __asm__("FUN_08ea27a4");
void writeGps(const char *text, int size) __asm__("FUN_08eca28c");

short gpsVersion()
{
    short version = s_gpsVersion;
    if (version <= 0) {
        SGpsData data;
        int error = readGpsData(&data);
        if (error < 0) {
            icbTrace(&traceIcb, s_versionFailed, error);
        } else if ((short)data.m_version > 0) {
            s_gpsVersion = data.m_version;
            icbTrace(&traceIcb, s_versionRead, data.m_version);
        }
        version = s_gpsVersion;
    }
    return version;
}

int gpsType()
{
    short version = gpsVersion();
    if (version >= 100 && version <= 199)
        return GPS_OTHER;
    if (version >= 200 && version <= 299)
        return GPS_200;
    if (version >= 360 && version <= 369)
        return GPS_360;
    if (version >= 400 && version <= 499)
        return GPS_400;
    if (version >= 10000 && version <= 10099)
        return GPS_10000;
    if (version >= 10100 && version <= 10199)
        return GPS_10100;
    return GPS_UNKNOWN;
}

void resetGps(const char *reason, int mode, int minimumTime)
{
    int now = readClock();
    if (!now)
        now = 1;
    if (s_resetTime && s_resetTime + minimumTime > now) {
        icbTrace(&traceIcb, s_justDone, reason, mode, minimumTime);
        return;
    }
    int isAllowed = 0;
    switch (mode) {
    case RESET_WARM:
    case RESET_COLD:
        isAllowed = 1;
        break;
    }
    if (isAllowed) {
        icbTrace(&traceIcb, s_sendReset, reason, mode);
        triggerReset(triggerPort(GPS_PORT), 0);
        s_resetTime = now;
    } else {
        icbTrace(&traceIcb, s_updateRunning, reason, mode, isAllowed);
    }
}

static inline int isChecked(unsigned length, int isAll)
{
    if (!length)
        return isAll;
    return 1;
}

void sendGpsLine(const char *line)
{
    char text[LINE_SIZE];
    unsigned length = 0;
    unsigned char checksum = 0;
    int isAll = 0;
    unsigned char character;
    switch (gpsType()) {
    case GPS_OTHER:
    case GPS_200:
    case GPS_360:
        while (*line) {
            character = *line++;
            checksum += character;
            text[length++] = character;
            if (length > MAX_LENGTH) {
                icbTrace(&traceIcbError, s_lineTooLong, -1, 449, line);
                return;
            }
        }
        break;
    default:
        isAll = 1;
    case GPS_10000:
    case GPS_10100:
        while (*line) {
            character = *line++;
            if (isChecked(length, isAll))
                checksum ^= character;
            text[length++] = character;
            if (length > MAX_LENGTH) {
                icbTrace(&traceIcbError, s_lineTooLong, -1, 489, line);
                return;
            }
        }
        break;
    }
    int size = formatText(text + length, LINE_SIZE - length, s_checksum, checksum);
    if (size < 0) {
        icbTrace(&traceIcbError, s_lineTooLong, -1, 501, line);
        return;
    }
    length += size;
    icbTrace(&traceIcb, s_sendLine, text + 1);
    writeGps(text, length);
}
