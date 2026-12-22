/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianSpeech.h"

extern const char ljogkij[] __asm__("s_09468c74");
extern const char krutoj[] __asm__("s_09468c7c");
extern const char pooMeshdunarodNojDoroGep[] __asm__("s_09468c84");
extern const char pooMeshdunarodNojDoroGe[] __asm__("s_09468ca8");
extern const char pooAwtoMagistrali[] __asm__("s_09468cc8");
extern const char pooNazionalNojDoroGep[] __asm__("s_09468ce0");
extern const char pooNazionalNojDoroGe[] __asm__("s_09468d00");
extern const char pooSkorostnojDoroGep[] __asm__("s_09468d20");
extern const char pooSkorostnojDoroGe[] __asm__("s_09468d3c");
extern const char poDoroGep[] __asm__("s_09468d58");
extern const char poDoroGe[] __asm__("s_09468d68");
extern const char naMeshdunarodNujuDoroGu[] __asm__("s_09468d78");
extern const char naAwtoMagistral[] __asm__("s_09468d9c");
extern const char naNazionalNujuDoroGu[] __asm__("s_09468db0");
extern const char naSkorostnujuDoroGu[] __asm__("s_09468dd0");
extern const char naaSewer[] __asm__("s_09468dec");
extern const char naaWostok[] __asm__("s_09468dfc");
extern const char naaJug[] __asm__("s_09468e0c");
extern const char naaSapad[] __asm__("s_09468e18");
extern const char naprawop[] __asm__("s_09468e48");
extern const char naprawo[] __asm__("s_09468e54");
extern const char nalewop[] __asm__("s_09468e5c");
extern const char nalewo[] __asm__("s_09468e64");
extern const char prjamo[] __asm__("s_09468e6c");
extern const char kkWaschejZelip[] __asm__("s_09468eb8");
extern const char kkWaschejPromeshutotschNojZelip[] __asm__("s_09468ecc");
extern const char wwRajonWaschejZelip[] __asm__("s_09468ef4");
extern const char tscheresS[] __asm__("s_09468f0c");
extern const char tscheresS2[] __asm__("s_09468f1c");

int roadKind(CRussianSpeech *speech) __asm__("FUN_082ce0a8");
void appendNumberWithUnit(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082ce15c");
void initSentence(CRussianSentence *sentence) __asm__("FUN_082cd780");

void appendExitNumber(CRussianSpeech *speech, CRussianText *text, int value) __asm__("FUN_082cd1b0");
void appendCurve(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd248");
void appendAlongRoad(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd2d0");
void appendOntoRoad(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd3d4");
void appendCompass(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd480");
void appendDirection(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd588");
void appendToDestination(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082cd6a4");
void appendDistanceNumber(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number) __asm__("FUN_082cd714");
void appendAfterDistance(CRussianSpeech *speech, CRussianText *text, int isPaused) __asm__("FUN_082cd794");

void appendExitNumber(CRussianSpeech *speech, CRussianText *text, int value)
{
    CRussianText words;
    CRussianNumber number;
    initText(&words);
    initNumber(&number, speech->m_isFinal, value, 1);
    numberText(&number, &words);
    if (!words.isEmpty())
        putText(text, textOf(&words));
    else
        putText(text, s_noText);
    destroyNumber(&number);
}

void appendCurve(CRussianSpeech *speech, CRussianText *text)
{
    switch (speech->m_curve) {
    case 1:
        putText(text, ljogkij);
        break;
    case 2:
        putText(text, krutoj);
        break;
    case 4:
        if (speech->m_curveNumber > 0)
            appendExitNumber(speech, text, speech->m_curveNumber);
        else
            unknownToken(speech, text);
        break;
    default:
        putText(text, s_noText);
    }
}

void appendAlongRoad(CRussianSpeech *speech, CRussianText *text)
{
    if (speech->m_street.m_isValid) {
        switch (roadKind(speech)) {
        case 0:
            putText(text, speech->m_isFinal ? pooMeshdunarodNojDoroGep : pooMeshdunarodNojDoroGe);
            break;
        case 1:
            putText(text, pooAwtoMagistrali);
            break;
        case 3:
            putText(text, speech->m_isFinal ? pooNazionalNojDoroGep : pooNazionalNojDoroGe);
            break;
        case 4:
            putText(text, speech->m_isFinal ? pooSkorostnojDoroGep : pooSkorostnojDoroGe);
            break;
        case 5:
            putText(text, speech->m_isFinal ? poDoroGep : poDoroGe);
            break;
        default:
            putText(text, s_noText);
        }
    } else
        putText(text, s_noText);
}

void appendOntoRoad(CRussianSpeech *speech, CRussianText *text)
{
    if (speech->m_street.m_isValid) {
        switch (roadKind(speech)) {
        case 0:
            putText(text, naMeshdunarodNujuDoroGu);
            break;
        case 1:
            putText(text, naAwtoMagistral);
            break;
        case 3:
            putText(text, naNazionalNujuDoroGu);
            break;
        case 4:
            putText(text, naSkorostnujuDoroGu);
            break;
        default:
            putText(text, s_noText);
        }
    } else
        putText(text, s_noText);
}

void appendCompass(CRussianSpeech *speech, CRussianText *text)
{
    if (speech->m_street.m_isValid) {
        switch (speech->m_street.m_kind) {
        case 2:
            putText(text, naaSewer);
            break;
        case 1:
            putText(text, naaWostok);
            break;
        case 4:
            putText(text, naaJug);
            break;
        case 3:
            putText(text, naaSapad);
            break;
        case 0:
            putText(text, s_noText);
            break;
        default:
            unknownToken(speech, text);
        }
    } else
        unknownToken(speech, text);
}

void appendDirection(CRussianSpeech *speech, CRussianText *text)
{
    switch (speech->m_direction) {
    case 1:
        putText(text, speech->m_isFinal ? naprawop : naprawo);
        break;
    case 2:
        putText(text, speech->m_isFinal ? nalewop : nalewo);
        break;
    case 3:
        putText(text, speech->m_token == 252 ? s_noText : prjamo);
        break;
    default:
        putText(text, s_noText);
    }
}

void appendToDestination(CRussianSpeech *speech, CRussianText *text)
{
    switch (speech->m_destination) {
    case 1:
        putText(text, kkWaschejZelip);
        break;
    case 2:
        putText(text, kkWaschejPromeshutotschNojZelip);
        break;
    case 3:
        putText(text, wwRajonWaschejZelip);
        break;
    default:
        putText(text, s_noText);
    }
}

void appendDistanceNumber(CRussianSpeech *speech, CRussianText *text, CRussianNumber *number)
{
    if (speech->m_distance.m_unit == 5) {
        CRussianText words;
        initText(&words);
        speech->unitText(number, &words);
        putText(text, textOf(&words));
    } else
        appendNumberWithUnit(speech, text, number);
}

void appendAfterDistance(CRussianSpeech *speech, CRussianText *text, int isPaused)
{
    CRussianSentence words;
    CRussianNumber number;
    initSentence(&words);
    initNumber(&number, speech->m_isFinal, speech->m_distance.m_value, 0);
    speech->appendDistance(&words, &number);
    if (words.m_text[0]) {
        if (isPaused)
            formatText(bufferOf(text), tscheresS, bufferOf(&words));
        else
            formatText(bufferOf(text), tscheresS2, bufferOf(&words));
    }
    destroyNumber(&number);
}
