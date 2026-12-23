/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 strncpy=0x0804b1ac __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" char *strncpy(char *target, const char *source, unsigned size);

struct SWheel {
    short m_width;
    UInt8 m_rim;
    UInt8 m_ratio;
    UInt8 m_pulses;
    char m_isReduced;
    char m_6[10];
};

struct SCalibration {
    SWheel m_wheel;
    short m_yaw;
    short m_pitch;
    char m_20[20];
};

struct SCalibrationRecord {
    int m_magic;
    SCalibration m_calibration;
    char m_name[20];
    char m_64[20];
};

enum { CalibrationMagic = 0x150c28d };
enum { ErrorMissing = -11, ErrorRange = -12, ErrorBusy = -13 };

extern const SWheel defaultWheel __asm__("d_09917334");
extern const char s_wait[] __asm__("s_099173fc");
extern const char s_stored[] __asm__("s_09917428");
extern const char s_failed[] __asm__("s_0991744c");
extern const char s_busy[] __asm__("s_09917474");
extern const char s_manual[] __asm__("s_09917498");
extern const char s_quick[] __asm__("s_099174a8");
extern const char s_self[] __asm__("s_099174bc");

int saveData(int key, int size, const void *data) __asm__("FUN_08e8b804");
int calibrationKey() __asm__("FUN_09388028");

int checkMounting(short yaw, short pitch) __asm__("FUN_08ee0664");
int setMounting(short yaw, short pitch, int distance) __asm__("FUN_08ee0634");
int getPulseDistance(const SWheel *wheel, int *distance) __asm__("FUN_08ee06a4");
int storeCalibration(SCalibrationRecord *record) __asm__("FUN_08ee07d8");
int calibrate(const SCalibration *calibration, int distance) __asm__("FUN_08ee08a8");
int calibrate(const SCalibration *calibration) __asm__("FUN_08ee0938");
int calibrateQuickly(const SCalibration *calibration) __asm__("FUN_08ee09d8");
void calibrateSelf() __asm__("FUN_08ee0a78");

inline short checkWheel(const SWheel *wheel)
{
    if (!wheel)
        return -1;
    if (wheel->m_width == 0)
        return ErrorMissing;
    if (wheel->m_width < 50 || wheel->m_width > 29999)
        return ErrorRange;
    if (wheel->m_rim == 0)
        return ErrorMissing;
    if (wheel->m_rim < 5 || wheel->m_rim > 50)
        return ErrorRange;
    if (wheel->m_ratio == 255)
        return ErrorMissing;
    if (wheel->m_ratio < 10 || wheel->m_ratio > 200)
        return ErrorRange;
    if (wheel->m_pulses == 0)
        return ErrorMissing;
    if (wheel->m_pulses < 1 || wheel->m_pulses > 199)
        return ErrorRange;
    if (static_cast<UInt8>(wheel->m_isReduced) == 255)
        return ErrorMissing;
    if (wheel->m_isReduced < 0 || wheel->m_isReduced > 1)
        return ErrorRange;
    return 0;
}

int getPulseDistance(const SWheel *wheel, int *distance)
{
    int isInvalid = !wheel | !distance;
    if (isInvalid)
        return -1;
    *distance = 0;
    int result = checkWheel(wheel);
    if (result != 0)
        return result;
    UInt8 pulses = wheel->m_pulses;
    if (pulses == 0)
        return ErrorRange;
    float height = static_cast<float>(static_cast<UInt16>(wheel->m_width)) * wheel->m_ratio / 100.0f;
    if (wheel->m_isReduced)
        height -= 3.0f;
    *distance = static_cast<int>((height + height + wheel->m_rim * 25.4f) * 3.14159f / pulses * 16.0f + 0.5f);
    return 0;
}

int storeCalibration(SCalibrationRecord *record)
{
    int hasFailed = 0;
    record->m_calibration.m_wheel.m_6[0] = 'r';
    record->m_magic = CalibrationMagic;
    for (short i = 1; i <= 2; i++) {
        short key;
        if (i == 1)
            key = calibrationKey() + 51;
        else
            key = calibrationKey() + 52;
        navTrace(&posNoticeTrace, s_wait);
        int result = saveData(static_cast<UInt16>(key), sizeof(*record), record);
        if (result == -8) {
            navTrace(&posErrorTrace, s_busy, i);
            return ErrorBusy;
        }
        if (result == 0) {
            navTrace(&posNoticeTrace, s_stored, i);
        } else {
            navTrace(&posErrorTrace, s_failed, i);
            hasFailed = 1;
        }
    }
    if (hasFailed)
        return -1;
    return 0;
}

int calibrate(const SCalibration *calibration, int distance)
{
    if (!calibration)
        return -1;
    SCalibrationRecord record;
    memset(&record, 0, sizeof(record));
    int result = checkMounting(calibration->m_yaw, calibration->m_pitch);
    if (result == 0) {
        memcpy(&record.m_calibration, calibration, sizeof(record.m_calibration));
        strncpy(record.m_name, s_manual, sizeof(record.m_name));
        result = storeCalibration(&record);
        if (result == 0)
            result = setMounting(record.m_calibration.m_yaw, record.m_calibration.m_pitch, distance);
    }
    return result;
}

int calibrate(const SCalibration *calibration)
{
    if (!calibration)
        return -1;
    SCalibrationRecord record;
    int distance;
    memset(&record, 0, sizeof(record));
    int result = checkMounting(calibration->m_yaw, calibration->m_pitch);
    if (result != 0)
        return result;
    result = getPulseDistance(&calibration->m_wheel, &distance);
    if (result != 0)
        return result;
    memcpy(&record.m_calibration, calibration, sizeof(record.m_calibration));
    strncpy(record.m_name, s_manual, sizeof(record.m_name));
    result = storeCalibration(&record);
    if (result != 0)
        return result;
    return setMounting(record.m_calibration.m_yaw, record.m_calibration.m_pitch, distance);
}

int calibrateQuickly(const SCalibration *calibration)
{
    if (!calibration)
        return -1;
    SCalibrationRecord record;
    memset(&record, 0, sizeof(record));
    int result = checkMounting(calibration->m_yaw, calibration->m_pitch);
    if (result == 0) {
        memcpy(&record.m_calibration, calibration, sizeof(record.m_calibration));
        memcpy(&record.m_calibration.m_wheel, &defaultWheel, sizeof(defaultWheel));
        strncpy(record.m_name, s_quick, sizeof(record.m_name));
        result = storeCalibration(&record);
        if (result == 0)
            result = setMounting(record.m_calibration.m_yaw, record.m_calibration.m_pitch, 0);
    }
    return result;
}

void calibrateSelf()
{
    SCalibrationRecord record;
    memset(&record, 0, sizeof(record));
    memcpy(&record.m_calibration.m_wheel, &defaultWheel, sizeof(defaultWheel));
    record.m_calibration.m_yaw = 999;
    record.m_calibration.m_pitch = 999;
    strncpy(record.m_name, s_self, sizeof(record.m_name));
    if (storeCalibration(&record) == 0)
        setMounting(999, 999, 0);
}
