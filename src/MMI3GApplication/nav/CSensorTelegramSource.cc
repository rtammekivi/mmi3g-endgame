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

enum { TELEGRAM_TEXT = 4 };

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
