/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SClockTime {
    char m_0[2];
    signed char m_minute;
    signed char m_hour;
};

struct SAnnouncement {
    int m_0[73];
    int m_format;
    const SClockTime *m_time;
    unsigned int m_flags;
};

extern const char s_invalid[] __asm__("s_09461b64");
extern const char s_time[] __asm__("s_09461b90");
extern const char s_noTime[] __asm__("s_09461b98");
extern const char s_minute[] __asm__("s_09461bc0");
extern const char s_wrongMinute[] __asm__("s_09461bc8");
extern const char s_hour[] __asm__("s_09461bf4");
extern const char s_wrongHour[] __asm__("s_09461bfc");

void setSpeechError(int level, const char *text, ...) __asm__("FUN_082aba08");
int dayHalf(short hour, short minute) __asm__("FUN_08edb724");
void zfs_uhrzeit_umrechnen(void *driver, SAnnouncement *data, short *hour, short *minute, short *half) __asm__("FUN_082ac614");

void zfs_uhrzeit_umrechnen(void *driver, SAnnouncement *data, short *hour, short *minute, short *half)
{
    data->m_flags |= 0x80000;
    if (!data->m_time) {
        rgTrace(&traceSpeech, s_invalid, s_time, 0);
        setSpeechError(2, s_noTime);
        return;
    }
    *hour = data->m_time->m_hour;
    *minute = data->m_time->m_minute;
    *half = 0;
    if (*minute > 59u) {
        rgTrace(&traceSpeech, s_invalid, s_minute, *minute);
        setSpeechError(2, s_wrongMinute);
        return;
    }
    if (*hour > 23u) {
        rgTrace(&traceSpeech, s_invalid, s_hour, *hour);
        setSpeechError(2, s_wrongHour);
        return;
    }
    if (data->m_format == 2) {
        switch (dayHalf(*hour, *minute)) {
        case 0:
            *half = 1;
            break;
        case 1:
            *half = 2;
            break;
        }
        *hour = (*hour + 11) % 12 + 1;
    }
}
