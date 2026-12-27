/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 memmove=0x0804929c snprintf=0x080492f0 */
#include "CSensorPhalanx.h"

extern "C" {
void *memmove(void *target, const void *source, unsigned size);
int snprintf(char *text, unsigned size, const char *format, ...);
}

extern const char formatFirst[] __asm__("s_09a1c5a8");
extern const char formatSatellite[] __asm__("s_09a1c5b4");
extern const char formatChecksum[] __asm__("s_09a1c5c4");

extern const char delimiters[] __asm__("s_09a1c77c");

enum {
    TELEGRAM_TEXT = 4,
    TELEGRAM_COMMAND = 5,
    TELEGRAM_MESSAGE = 21,
    TELEGRAM_POSITION = 23,
    TELEGRAM_RECORD = 24,
    TELEGRAM_26 = 26,
    TELEGRAM_SOLUTION = 28
};

class CSentenceReader {
public:
    void begin(const char *text, int isStrict) __asm__("FUN_08e7de9c");
    int hasWord(const char *word) __asm__("FUN_08e7de38");

private:
    int m_0[8];
};

int restoreSolution(const char *saved, CSensorGpsData *data) __asm__("FUN_08e7bbc0");

void CSensorTelegramSource::trace(const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    sensorPhalanx()->debug(format, arguments);
}

void CSensorTelegramSource::logSatellites(const CSensorGpsData *data)
{
    if (data->m_4 == 4 || data->m_quality > 9999)
        return;
    if (sensorPhalanx()->m_4240 > 0 && sensorPhalanx()->m_4240 < 3 && data->m_hasSatellites) {
        enum { TextSize = 260 };

        CSensorPositionTelegram telegram;
        telegram.m_type = TELEGRAM_TEXT;
        telegram.m_identifier = data->m_time;
        char *text = telegram.m_text;
        int length = snprintf(text, TextSize, formatFirst, data->m_satelliteCount);
        for (int i = 0; i < data->m_satelliteCount; i++)
            length += snprintf(text + length, TextSize - length, formatSatellite, data->m_satellites[i], data->m_signals[i], data->m_averages[i]);
        int checksum = m_receiver.checksum(text);
        length += snprintf(text + length, TextSize - length, formatChecksum, checksum);
        memmove(text, text + 1, length--);
        log(&telegram, length + 6);
    }
}

const CSensorPositionTelegram *CSensorTelegramSource::next(CSensorPositionTelegram *const telegram, int size, CSensorPositionTelegram *target)
{
    if (telegram->m_type != TELEGRAM_COMMAND)
        log(telegram, size);
    if (telegram->m_type == TELEGRAM_COMMAND) {
        CSensorGpsRecord record;
        CSensorPositionTelegram decoded;
        CSentenceReader reader;
        int length;
        reader.begin(telegram->m_data, 0);
        reader.hasWord(delimiters);
        if (m_text.decode(&reader, &decoded, &length)) {
            memcpy(telegram, &decoded, sizeof *telegram);
            m_isCoded = 1;
            log(telegram, length);
            if (telegram->m_type == TELEGRAM_26)
                return 0;
        } else if (m_receiver.readRecord(&reader, &record)) {
            if (!m_isCoded) {
                target->m_type = TELEGRAM_RECORD;
                memcpy(target->m_data, &record, sizeof record);
                return target;
            }
        } else if (simulate(&reader)) {
            return 0;
        }
    }
    if (telegram->m_type == TELEGRAM_TEXT) {
        CSensorPositionTelegram result;
        result.m_type = TELEGRAM_POSITION;
        if (m_receiver.readText(telegram->m_text, (CSensorGpsData *)result.m_data, telegram->m_identifier)) {
            if (!m_receiver.hasSatellites())
                logSatellites((CSensorGpsData *)result.m_data);
            return finish(&result, sizeof result.m_data, target);
        }
    } else if (telegram->m_type == TELEGRAM_MESSAGE) {
        CSensorPositionTelegram result;
        result.m_type = TELEGRAM_POSITION;
        if (m_receiver.readMessage(telegram->m_data, (CSensorGpsData *)result.m_data, 0)) {
            logSatellites((CSensorGpsData *)result.m_data);
            return finish(&result, sizeof result.m_data, target);
        }
    } else if (telegram->m_type == TELEGRAM_SOLUTION) {
        CSensorGpsData data;
        CSensorPositionTelegram result;
        restoreSolution(telegram->m_data, &data);
        memcpy(result.m_data, &data, sizeof data);
        result.m_type = TELEGRAM_POSITION;
        return finish(&result, sizeof result.m_data, target);
    } else if (telegram->m_type == TELEGRAM_COMMAND) {
        CSentenceReader reader;
        reader.begin(telegram->m_data, 0);
        reader.hasWord(delimiters);
        execute(&reader);
    } else {
        return telegram;
    }
    return 0;
}
