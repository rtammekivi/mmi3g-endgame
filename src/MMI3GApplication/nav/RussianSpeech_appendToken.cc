/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char wyesdp[] __asm__("s_09468f2c");
extern const char wyesd[] __asm__("s_09468f34");
extern const char wnimanie[] __asm__("s_09468f3c");

void appendToDestination(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd6a4");
void appendAtDestination(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd634");
void appendOntoRoad(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd3d4");
void appendAlongRoad(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd2d0");
void appendDirection(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd588");
void appendSide(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd518");
void appendTurn(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd620");
void appendCurve(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd248");
void appendExitNumber(CRussianSpeech *speech, CRussianText *text, int value) __asm__("FUN_082cd1b0");
void appendAfterDistance(CRussianSpeech *speech, CRussianText *text, int isPaused) __asm__("FUN_082cd794");
void appendCompass(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd480");

void appendRussianToken(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd848");

void appendRussianToken(CRussianSpeech *speech, CRussianText *text)
{
    switch (speech->m_token) {
    case 245:
        putText(text, speech->m_isFinal ? wyesdp : wyesd);
        break;
    case 238:
        speech->m_usedParts |= 0x40000000;
        appendToDestination(speech, text);
        break;
    case 253:
        speech->m_usedParts |= 0x40000000;
        appendAtDestination(speech, text);
        break;
    case 250: {
        CRussianNumber number;
        speech->m_usedParts |= 0x10000000;
        initNumber(&number, 0, speech->m_street.m_number, 0);
        speech->appendStreet(text, &number);
        destroyNumber(&number);
        break;
    }
    case 241:
        speech->m_usedParts |= 0x10000000;
        appendOntoRoad(speech, text);
        break;
    case 242:
        speech->m_usedParts |= 0x10000000;
        appendAlongRoad(speech, text);
        break;
    case 246:
    case 252:
        speech->m_usedParts |= 0x4000000;
        appendDirection(speech, text);
        break;
    case 236:
        speech->m_usedParts |= 0x4000000;
        appendSide(speech, text);
        break;
    case 237:
        speech->m_usedParts |= 0x4000000;
        appendTurn(speech, text);
        break;
    case 239: {
        CRussianNumber number;
        CRussianText words;
        speech->m_usedParts |= 0x800000;
        initText(&words);
        initNumber(&number, speech->m_isFinal, speech->m_exitNumber, 2);
        numberText(&number, &words);
        putText(text, textOf(&words));
        destroyNumber(&number);
        break;
    }
    case 240:
        appendCurve(speech, text);
        break;
    case 248:
    case 249:
        speech->m_usedParts |= 0x800000;
        appendExitNumber(speech, text, speech->m_exitNumber);
        break;
    case 234:
        speech->m_usedParts |= 0x200000;
        putText(text, s_noText);
        if (speech->m_distance.m_isValid)
            appendAfterDistance(speech, text, 0);
        break;
    case 233:
        speech->m_usedParts |= 0x200000;
        putText(text, s_noText);
        if (speech->m_distance.m_isValid)
            appendAfterDistance(speech, text, 1);
        break;
    case 251:
        speech->m_usedParts |= 0x200000;
        if (speech->m_distance.m_isValid) {
            CRussianNumber number;
            initNumber(&number, speech->m_isFinal, speech->m_distance.m_value, 0);
            speech->appendDistance(text, &number);
            destroyNumber(&number);
        } else
            putText(text, s_noText);
        break;
    case 235:
        speech->m_usedParts |= 0x200000;
        if (speech->m_distance.m_isValid)
            appendAfterDistance(speech, text, 0);
        else
            putText(text, speech->m_distance.m_value == 0 ? wnimanie : s_noText);
        break;
    case 244:
        speech->m_usedParts |= 0x10000000;
        appendCompass(speech, text);
        break;
    case 247: {
        CRussianNumber hour;
        CRussianNumber minute;
        speech->m_usedParts |= 0x80000;
        initNumber(&hour, 0, 0, 0);
        initNumber(&minute, 0, 0, 0);
        speech->appendArrival(text, &hour, &minute);
        destroyNumber(&minute);
        destroyNumber(&hour);
        break;
    }
    case 254: {
        CRussianNumber number;
        speech->m_usedParts |= 0x800000;
        initNumber(&number, 1, speech->m_exitNumber, 0);
        speech->appendExit(text, &number);
        destroyNumber(&number);
        break;
    }
    case 243:
        putText(text, s_noText);
        break;
    case 255:
        putText(text, s_noText);
        break;
    default:
        unknownToken(speech, text);
    }
}
