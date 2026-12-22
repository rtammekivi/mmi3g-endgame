/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern int s_infoTrace[] __asm__("d_09cb7b44");
extern const char *const s_dayParts[] __asm__("d_0946d864");

extern const char o[] __asm__("s_0946c394");
extern const char emptyText[] __asm__("s_0946c3d4");
extern const char hundred[] __asm__("s_0946d254");
extern const char pvz[] __asm__("s_0946d290");
extern const char pnz[] __asm__("s_0946d294");
extern const char zfsEngl[] __asm__("s_0946d32c");
extern const char zfsEnglDParamNull[] __asm__("s_0946d434");
extern const char zfsParamNull[] __asm__("s_0946d454");
extern const char destinationp[] __asm__("s_0946d468");
extern const char destination[] __asm__("s_0946d478");
extern const char stopover[] __asm__("s_0946d484");
extern const char tDestination[] __asm__("s_0946d490");
extern const char destinationArea[] __asm__("s_0946d4a0");
extern const char tDestarea[] __asm__("s_0946d4b4");
extern const char theeInterState[] __asm__("s_0946d4c0");
extern const char theHighway[] __asm__("s_0946d4d4");
extern const char theEuropeanHighway[] __asm__("s_0946d4e0");
extern const char theFreeway[] __asm__("s_0946d4f8");
extern const char theNationalRoad[] __asm__("s_0946d504");
extern const char theMajorRoad[] __asm__("s_0946d518");
extern const char theeExpressway[] __asm__("s_0946d528");
extern const char therRoad[] __asm__("s_0946d538");
extern const char interState[] __asm__("s_0946d544");
extern const char route[] __asm__("s_0946d554");
extern const char highway[] __asm__("s_0946d55c");
extern const char east[] __asm__("s_0946d564");
extern const char north[] __asm__("s_0946d56c");
extern const char west[] __asm__("s_0946d574");
extern const char south[] __asm__("s_0946d57c");
extern const char to[] __asm__("s_0946d584");
extern const char nex[] __asm__("s_0946d588");
extern const char next[] __asm__("s_0946d58c");
extern const char tForDist[] __asm__("s_0946d594");
extern const char tInDistKm[] __asm__("s_0946d5a0");
extern const char tInDist[] __asm__("s_0946d5b0");
extern const char forText[] __asm__("s_0946d5bc");
extern const char in[] __asm__("s_0946d5c0");
extern const char metres[] __asm__("s_0946d5c4");
extern const char kilometer[] __asm__("s_0946d5cc");
extern const char s[] __asm__("s_0946d5d8");
extern const char feet[] __asm__("s_0946d5dc");
extern const char aaQuarterOfA[] __asm__("s_0946d5e4");
extern const char halfA[] __asm__("s_0946d5f8");
extern const char threeQuarterSOfA[] __asm__("s_0946d600");
extern const char zfsEnglQuarterLuNichtBehandelt[] __asm__("s_0946d618");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_0946d640");
extern const char mile[] __asm__("s_0946d660");
extern const char yards[] __asm__("s_0946d668");
extern const char signpostSNichtGesprochen[] __asm__("s_0946d670");
extern const char towardS[] __asm__("s_0946d690");
extern const char argumentText[] __asm__("s_0946d69c");
extern const char again[] __asm__("s_0946d6a0");
extern const char noon[] __asm__("s_0946d6a8");
extern const char midnight[] __asm__("s_0946d6b0");
extern const char zero[] __asm__("s_0946d6bc");
extern const char oClock[] __asm__("s_0946d6c4");
extern const char zfsEnglDTokenDNichtBehandelt[] __asm__("s_0946d6cc");
extern const char zfsTokenNichtBehandelt[] __asm__("s_0946d6f4");

int countSpeakable(const char *text) __asm__("FUN_082f1d64");
int appendAmericanCardinal(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d5e78");
int appendAmericanNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d5c90");
int appendAmericanDigits(CSpeechText *text, int value, int isFinal) __asm__("FUN_082d5f34");
int appendAmericanDigit(CSpeechText *text, int value, int isFinal) __asm__("FUN_082d5c54");
int appendAmericanOrdinal(CSpeechText *text, int value, int isSplit) __asm__("FUN_082d5ec8");
int appendAmericanArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form) __asm__("FUN_082d60ec");

int appendAmericanToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082d6334");

static inline int speakAmericanRoad(CSpeechText *text, const SSpeechParameters *parameters, int isGeneral)
{
    const SSpeechRoad *road = roadOf(parameters);
    int kind = 0;
    if (isExpressway(road->m_class) || road->m_class == 25)
        kind = 7;
    else if (isFederalRoad(road->m_class))
        kind = 6;
    else if (isInterstate(road->m_class))
        kind = 1;
    else if (isHighway(road->m_class))
        kind = 2;
    else if (isMotorway(road->m_class))
        kind = 4;
    else if (isInternationalRoad(road->m_class))
        kind = 3;
    else if (isNationalRoad(road->m_class))
        kind = 5;
    switch (kind) {
    case 1:
        return appendText(text, theeInterState);
    case 2:
        return appendText(text, theHighway);
    case 3:
        return appendText(text, theEuropeanHighway);
    case 4:
        return appendText(text, theFreeway);
    case 5:
        return appendText(text, theNationalRoad);
    case 6:
        return appendText(text, theMajorRoad);
    case 7:
        return appendText(text, theeExpressway);
    }
    if (!isGeneral) {
        unknownRoad();
        return 0;
    }
    return appendText(text, therRoad);
}

int appendAmericanToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    const char *suffix;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsEnglDParamNull, 939);
        speechError(3, zfsParamNull);
        return 0;
    }
    switch (token) {
    case 255:
        return appendText(text, emptyText);
    case 254:
        switch (targetKindOf(parameters)) {
        case 1:
        case 3:
            return appendText(text, text->m_isFinal ? destinationp : destination);
        case 2:
        case 4:
            return appendText(text, stopover);
        }
        unknownValue(text, zfsEngl, tDestination, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 1:
            return appendText(text, text->m_isFinal ? destinationp : destination);
        case 2:
            return appendText(text, stopover);
        case 3:
        case 4:
            return appendText(text, destinationArea);
        }
        unknownValue(text, zfsEngl, tDestarea, targetKindOf(parameters));
        return 0;
    case 251:
        kind = 1;
    case 252:
        return (short)speakAmericanRoad(text, parameters, kind);
    case 227: {
        road = roadOf(parameters);
        suffix = roadSuffixOf(road, 2);
        if (road->m_class == 66)
            appendText(text, interState);
        else if (((road->m_class == 68 || road->m_class == 9) != 0) || road->m_class == 10)
            appendText(text, route);
        else if (road->m_class == 11)
            appendText(text, highway);
        else
            appendRoadPrefix(text, parameters, pvz);
        short number = roadNumber(road);
        if (number <= 99 || number % 100 == 0) {
            appendAmericanCardinal(text, !suffix && text->m_isFinal, number);
        } else {
            short hundreds = number / 100;
            short rest = number % 100;
            if (rest <= 9) {
                appendAmericanDigits(text, number, !suffix && text->m_isFinal);
            } else {
                appendText(text, pvz);
                appendAmericanDigit(text, hundreds, 0);
                appendAmericanNumber(text, !suffix && text->m_isFinal, rest);
                if (!text->m_isFinal)
                    appendText(text, pnz);
            }
        }
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 230:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, east);
        case 2:
            return appendText(text, north);
        case 3:
            return appendText(text, west);
        case 4:
            return appendText(text, south);
        }
        break;
    case 229:
        return appendText(text, pnz);
    case 226:
        return appendAmericanArticle(text, parameters, 2, 0, 3);
    case 232:
        return appendAmericanArticle(text, parameters, 1, 1, 2);
    case 250:
        return appendAmericanArticle(text, parameters, 0, 1, 0);
    case 238:
        return appendAmericanArticle(text, parameters, 0, 0, 3);
    case 237:
        return appendAmericanArticle(text, parameters, 0, 0, 8);
    case 233:
        return appendAmericanArticle(text, parameters, 1, 1, 1);
    case 231:
        return appendAmericanArticle(text, parameters, 1, 0, 3);
    case 236:
        if (turnSide(parameters) != 2 && turnSide(parameters) != 1)
            return appendText(text, emptyText);
        appendText(text, to);
    case 225:
        return appendAmericanArticle(text, parameters, 2, 0, 1);
    case 249:
        switch (turnSide(parameters)) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            return appendAmericanCardinal(text, text->m_isFinal, turnSide(parameters) - 4);
        }
        return appendAmericanArticle(text, parameters, 0, 0, 1);
    case 248:
        return appendAmericanArticle(text, parameters, 0, 0, 4);
    case 247:
        return appendAmericanArticle(text, parameters, 0, 0, 5);
    case 244:
        if (countOf(parameters) <= 1)
            return appendText(text, nex);
        kind = 1;
        goto ordinal;
    case 245:
        if (countOf(parameters) <= 1)
            return appendText(text, next);
        goto ordinal;
    case 234:
        kind = 1;
    case 246:
    ordinal:
        return appendAmericanOrdinal(text, countOf(parameters), kind);
    case 243:
        name = tForDist;
        kind = 1;
        goto whole;
    case 241:
        name = tInDistKm;
    whole:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 242:
        name = tInDist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsEngl, name, distanceOf(parameters));
            return 0;
        }
        appendText(text, kind ? forText : in);
        switch (unitOf(parameters)) {
        case 1:
            appendAmericanCardinal(text, 0, distanceOf(parameters));
            return appendText(text, metres);
        case 2:
            appendAmericanCardinal(text, 0, distanceOf(parameters));
            appendText(text, kilometer);
            return appendText(text, distanceOf(parameters) == 1 ? emptyText : s);
        case 3:
            appendAmericanCardinal(text, 0, distanceOf(parameters));
            return appendText(text, feet);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, aaQuarterOfA);
                break;
            case 2:
                appendText(text, halfA);
                break;
            case 3:
                appendText(text, threeQuarterSOfA);
                break;
            default:
                rgTrace(s_errorTrace, zfsEnglQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, mile);
        }
        case 4:
            appendAmericanCardinal(text, 0, distanceOf(parameters));
            return appendText(text, yards);
        case 6:
            appendAmericanCardinal(text, 0, distanceOf(parameters));
            appendText(text, mile);
            return appendText(text, distanceOf(parameters) == 1 ? emptyText : s);
        }
        unknownValue(text, zfsEngl, name, unitOf(parameters));
        return 0;
    case 240: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        if (countSpeakable(direction->m_text) <= 0) {
            rgTrace(s_infoTrace, signpostSNichtGesprochen, direction->m_text);
            return appendText(text, emptyText);
        }
        appendText(text, towardS);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 235: {
        suffix = emptyText;
        if (hasPhrase(phrasesOf(parameters), 4))
            suffix = again;
        return appendText(text, suffix);
    }
    case 239: {
        char number[4];
        short hour;
        short minute;
        short second;
        int isFinal = text->m_isFinal;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (second)
            isFinal = 0;
        if (hour == 12 && minute == 0) {
            if (second == 1)
                return appendText(text, noon);
            if (second == 2)
                return appendText(text, midnight);
        }
        if (hour == 0)
            appendText(text, zero);
        else
            appendAmericanNumber(text, 0, hour);
        if (minute != 0) {
            if (minute <= 9)
                appendText(text, o);
            appendAmericanNumber(text, isFinal, minute);
        }
        if (minute == 0 && second == 0) {
            if (hour <= 12)
                appendText(text, oClock);
            else
                appendText(text, hundred);
        }
        return appendText(text, s_dayParts[second]);
    }
    case 224:
        return appendAmericanCardinal(text, text->m_isFinal, roadNumber(roadOf(parameters)));
    case 228:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        return appendAmericanCardinal(text, text->m_isFinal, countOf(parameters));
    }
    rgTrace(s_errorTrace, zfsEnglDTokenDNichtBehandelt, 1516, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
