/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

void setDistance(SRussianDistance *distance, const SSpeechRequest *request) __asm__("FUN_082cdffa");
void setTime(SRussianTime *const time, const SSpeechRequest *request) __asm__("FUN_082ce046");
void setStreet(SRussianStreet *street, const SSpeechRequest *source) __asm__("FUN_082ce804");

void initRussianSpeech(CRussianSpeech *speech, int isFinal, int token, const SSpeechRequest *request) __asm__("FUN_082ce87c");

void initRussianSpeech(CRussianSpeech *speech, int isFinal, int token, const SSpeechRequest *request)
{
    speech->m_isFinal = isFinal;
    speech->m_token = token;
    speech->m_usedParts = 0;
    assignText(&speech->m_text, request->m_text ? request->m_text : s_emptyText);
    speech->m_direction = request->m_direction;
    speech->m_exitNumber = request->m_exitNumber;
    speech->m_destination = request->m_destination;
    speech->m_2a4 = request->m_138;
    speech->m_curve = request->m_curve;
    speech->m_curveNumber = request->m_curveNumber;
    setDistance(&speech->m_distance, request);
    setTime(&speech->m_time, request);
    setStreet(&speech->m_street, request);
}
