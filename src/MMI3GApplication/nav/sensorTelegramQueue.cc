/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcpy -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 */
#include "CSensorQueue.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
unsigned strlen(const char *text);
}

enum { SIMULATED = 0x12345678, WARNING_INTERVAL = 9, TEXT_SIZE = 260 };

enum {
    TELEGRAM_WHEEL = 1,
    TELEGRAM_GYRO = 2,
    TELEGRAM_EXTERNAL_GYRO = 3,
    TELEGRAM_GPS = 4,
    TELEGRAM_TEXT = 5,
    TELEGRAM_SIMULATED_WHEEL = 6,
    TELEGRAM_SIMULATED_GYRO = 7,
    TELEGRAM_SIMULATED_GPS = 8,
    TELEGRAM_UBLOX = 21,
    TELEGRAM_TEMPERATURE = 22,
    TELEGRAM_SIMULATED_POSITION = 23,
    TELEGRAM_SIMULATED_SATELLITES = 28,
    TELEGRAM_SIMULATED_UBLOX = 31,
    TELEGRAM_SIMULATED_TEMPERATURE = 32,
    TELEGRAM_SIMULATED_EXTERNAL_GYRO = 33
};

struct SSensorTelegram {
    int m_type;
    char m_data[432];
};

extern int wheelSource __asm__("d_09a5fa24");
extern int gyroSource __asm__("d_09a5fa28");
extern int externalGyroSource __asm__("d_09a5fa2c");
extern int gpsSource __asm__("d_09a5fa30");
extern int ubloxSource __asm__("d_09a5fa34");
extern int temperatureSource __asm__("d_09a5fa38");
extern short wheelCount __asm__("d_09a5fa3c");
extern short gyroCount __asm__("d_09a5fa3e");
extern short externalGyroCount __asm__("d_09a5fa40");
extern short gpsCount __asm__("d_09a5fa42");
extern short ubloxCount __asm__("d_09a5fa44");
extern short temperatureCount __asm__("d_09a5fa46");
extern const char textWheel[] __asm__("s_09a1c890");
extern const char textGyro[] __asm__("s_09a1c898");
extern const char textExternalGyro[] __asm__("s_09a1c8a0");
extern const char textGps[] __asm__("s_09a1c8a8");
extern const char textUblox[] __asm__("s_09a1c8ac");
extern const char textTemperature[] __asm__("s_09a1c8b8");

void warnSimulation(const char *name) __asm__("FUN_093835f0");
void putTelegram(const SSensorTelegram *telegram, int size) __asm__("FUN_0938329c");
void putTextTelegram(const char *text) __asm__("FUN_0938358c");

static inline void putEntry(const void *data, int size)
{
    int length = size;
    if (sensorQueue.m_isOpen && sensorQueue.getFree() >= size + (int)sizeof length) {
        sensorQueue.put(&length, sizeof length);
        sensorQueue.put(data, length);
        sensorQueue.m_putAmount++;
    }
}

#define CHECK_SOURCE(source, count, name) \
    if (source == SIMULATED) { \
        count++; \
        if (count > WARNING_INTERVAL) { \
            count = 0; \
            warnSimulation(name); \
        } \
        return; \
    } \
    break;

void putTelegram(const SSensorTelegram *telegram, int size)
{
    const SSensorTelegram *entry = telegram;
    if (size > (int)sizeof *telegram)
        return;
    SSensorTelegram copy;
    switch (telegram->m_type) {
    case TELEGRAM_WHEEL:
        CHECK_SOURCE(wheelSource, wheelCount, textWheel)
    case TELEGRAM_GYRO:
        CHECK_SOURCE(gyroSource, gyroCount, textGyro)
    case TELEGRAM_EXTERNAL_GYRO:
        CHECK_SOURCE(externalGyroSource, externalGyroCount, textExternalGyro)
    case TELEGRAM_GPS:
        CHECK_SOURCE(gpsSource, gpsCount, textGps)
    case TELEGRAM_UBLOX:
        CHECK_SOURCE(ubloxSource, ubloxCount, textUblox)
    case TELEGRAM_TEMPERATURE:
        CHECK_SOURCE(temperatureSource, temperatureCount, textTemperature)
    case TELEGRAM_SIMULATED_WHEEL:
        wheelSource = SIMULATED;
        memcpy(&copy, telegram, 18);
        copy.m_type = TELEGRAM_WHEEL;
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_GYRO:
        gyroSource = SIMULATED;
        memcpy(&copy, telegram, 12);
        copy.m_type = TELEGRAM_GYRO;
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_EXTERNAL_GYRO:
        externalGyroSource = SIMULATED;
        memcpy(&copy, telegram, 16);
        copy.m_type = TELEGRAM_EXTERNAL_GYRO;
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_GPS:
        gpsSource = SIMULATED;
        memcpy(&copy, telegram, 266);
        copy.m_type = TELEGRAM_GPS;
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_UBLOX:
        ubloxSource = SIMULATED;
        memcpy(&copy, telegram, 268);
        copy.m_type = TELEGRAM_UBLOX;
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_POSITION:
        gpsSource = SIMULATED;
        ubloxSource = SIMULATED;
        memcpy(&copy, telegram, 436);
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_SATELLITES:
        gpsSource = SIMULATED;
        ubloxSource = SIMULATED;
        memcpy(&copy, telegram, 160);
        entry = &copy;
        break;
    case TELEGRAM_SIMULATED_TEMPERATURE:
        temperatureSource = SIMULATED;
        memcpy(&copy, telegram, 10);
        copy.m_type = TELEGRAM_TEMPERATURE;
        entry = &copy;
        break;
    }
    putEntry(entry, size);
}

void putTextTelegram(const char *text)
{
    SSensorTelegram telegram;
    int size = strlen(text);
    size++;
    telegram.m_type = TELEGRAM_TEXT;
    if (size > TEXT_SIZE) {
        size = TEXT_SIZE;
        telegram.m_data[size - 1] = 0;
    }
    memcpy(telegram.m_data, text, size);
    putTelegram(&telegram, size + sizeof telegram.m_type);
}
