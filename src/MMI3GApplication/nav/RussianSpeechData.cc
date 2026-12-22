/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const short *const s_lowerCase __asm__("d_09a610ec");

int isMotorway(int roadClass) __asm__("FUN_08edbfe4");
int isInternationalRoad(int roadClass) __asm__("FUN_08edbfcc");
int isNationalRoad(int roadClass) __asm__("FUN_08edbfb4");

void setDistance(SRussianDistance *distance, const SSpeechRequest *request) __asm__("FUN_082cdffa");
void clearTime(SRussianTime *const time) __asm__("FUN_082ce026");
void setTime(SRussianTime *const time, const SSpeechRequest *request) __asm__("FUN_082ce046");
int roadKind(CRussianSpeech *speech) __asm__("FUN_082ce0a8");
void lowerText(char *text) __asm__("FUN_082ce118");

void setDistance(SRussianDistance *distance, const SSpeechRequest *request)
{
    distance->m_isValid = request->m_distance - 1U <= 997;
    if (distance->m_isValid) {
        distance->m_value = request->m_distance;
        distance->m_unit = request->m_distanceUnit;
    }
}

void clearTime(SRussianTime *const time)
{
    time->m_isValid = 0;
    time->m_format = 1;
    time->m_minute = 0;
    time->m_hour = 0;
}

void setTime(SRussianTime *const time, const SSpeechRequest *request)
{
    time->m_isValid = request->m_time != 0;
    if (time->m_isValid) {
        time->m_format = request->m_timeFormat;
        time->m_hour = request->m_time[3];
        time->m_minute = request->m_time[2];
    }
}

int roadKind(CRussianSpeech *speech)
{
    if (isMotorway(speech->m_street.m_roadClass))
        return 1;
    if (isInternationalRoad(speech->m_street.m_roadClass))
        return 0;
    if (isNationalRoad(speech->m_street.m_roadClass))
        return 3;
    return speech->m_street.m_roadClass == 52 ? 4 : 5;
}

void lowerText(char *text)
{
    for (unsigned int i = 0; i < textLength(text); i++)
        text[i] = s_lowerCase[text[i]];
}
