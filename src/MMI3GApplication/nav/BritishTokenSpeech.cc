/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char *const s_dayParts[] __asm__("d_09475928");

extern const char o[] __asm__("s_094743a8");
extern const char emptyText[] __asm__("s_094743e8");
extern const char pvz[] __asm__("s_0947535c");
extern const char zfsEngl[] __asm__("s_094753f8");
extern const char the[] __asm__("s_09475474");
extern const char ther[] __asm__("s_09475480");
extern const char zfsEnglDParamNull[] __asm__("s_09475504");
extern const char zfsParamNull[] __asm__("s_09475524");
extern const char destinationp[] __asm__("s_09475538");
extern const char destination[] __asm__("s_09475548");
extern const char stopover[] __asm__("s_09475554");
extern const char tDestination[] __asm__("s_09475560");
extern const char destinationArea[] __asm__("s_09475570");
extern const char tDestarea[] __asm__("s_09475584");
extern const char theeInterState[] __asm__("s_09475590");
extern const char motorwayp[] __asm__("s_094755a4");
extern const char motorway[] __asm__("s_094755b0");
extern const char theEuropean[] __asm__("s_094755bc");
extern const char route[] __asm__("s_094755cc");
extern const char theNationalRoad[] __asm__("s_094755d4");
extern const char theMajorRoad[] __asm__("s_094755e8");
extern const char thePrimaryRoute[] __asm__("s_094755f8");
extern const char therRoad[] __asm__("s_0947560c");
extern const char thee[] __asm__("s_09475618");
extern const char east[] __asm__("s_09475620");
extern const char north[] __asm__("s_09475628");
extern const char west[] __asm__("s_09475630");
extern const char south[] __asm__("s_09475638");
extern const char tKeepRl[] __asm__("s_09475640");
extern const char goStraightOn[] __asm__("s_0947564c");
extern const char keep[] __asm__("s_0947565c");
extern const char nex[] __asm__("s_09475664");
extern const char next[] __asm__("s_09475668");
extern const char tForDist[] __asm__("s_09475670");
extern const char tInDistKm[] __asm__("s_0947567c");
extern const char tInDist[] __asm__("s_0947568c");
extern const char forText[] __asm__("s_09475698");
extern const char in[] __asm__("s_0947569c");
extern const char metres[] __asm__("s_094756a0");
extern const char kilometer[] __asm__("s_094756a8");
extern const char s[] __asm__("s_094756b4");
extern const char feet[] __asm__("s_094756b8");
extern const char aaQuarterOfA[] __asm__("s_094756c0");
extern const char halfA[] __asm__("s_094756d4");
extern const char threeQuarterSOfA[] __asm__("s_094756dc");
extern const char zfsEnglQuarterLuNichtBehandelt[] __asm__("s_094756f4");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_0947571c");
extern const char mile[] __asm__("s_0947573c");
extern const char yards[] __asm__("s_09475744");
extern const char towardS[] __asm__("s_0947574c");
extern const char argumentText[] __asm__("s_09475758");
extern const char again[] __asm__("s_0947575c");
extern const char noon[] __asm__("s_09475764");
extern const char midnight[] __asm__("s_0947576c");
extern const char zero[] __asm__("s_09475778");
extern const char oClock[] __asm__("s_09475788");
extern const char zfsEnglDTokenDNichtBehandelt[] __asm__("s_09475790");
extern const char zfsTokenNichtBehandelt[] __asm__("s_094757b8");

int appendBritishCardinal(CSpeechText *text, int isFinal, int value) __asm__("FUN_082deee0");
int appendBritishHundreds(CSpeechText *text, int isFinal, int value) __asm__("FUN_082def30");
int appendBritishDigits(CSpeechText *text, int value, int isFinal) __asm__("FUN_082df004");
int appendBritishOrdinal(CSpeechText *text, int value, int isSplit) __asm__("FUN_082def98");
int appendBritishArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form) __asm__("FUN_082df18c");

int appendBritishToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082df3d8");

static inline int speakBritishRoad(CSpeechText *text, const SSpeechParameters *parameters, int isGeneral)
{
    const SSpeechRoad *road = roadOf(parameters);
    int kind = 0;
    if (isFederalRoad(road->m_class) || road->m_class == 25)
        kind = 5;
    else if (isExpressway(road->m_class))
        kind = 6;
    else if (isInterstate(road->m_class))
        kind = 1;
    else if (isMotorway(road->m_class))
        kind = 2;
    else if (isInternationalRoad(road->m_class))
        kind = 3;
    else if (isNationalRoad(road->m_class))
        kind = 4;
    switch (kind) {
    case 1:
        return appendText(text, theeInterState);
    case 2:
        appendText(text, the);
        return appendText(text, text->m_isFinal ? motorwayp : motorway);
    case 3:
        appendText(text, theEuropean);
        return appendText(text, route);
    case 4:
        return appendText(text, theNationalRoad);
    case 5:
        return appendText(text, theMajorRoad);
    case 6:
        return appendText(text, thePrimaryRoute);
    }
    if (!isGeneral) {
        unknownRoad();
        return 0;
    }
    return appendText(text, therRoad);
}

int appendBritishToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsEnglDParamNull, 1135);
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
        return (short)speakBritishRoad(text, parameters, kind);
    case 250: {
        road = roadOf(parameters);
        switch (road->m_class) {
        case 9:
        case 10:
        case 68:
            appendText(text, ther);
            appendText(text, route);
            kind = 1;
            break;
        }
        if (isInterstate(road->m_class)) {
            appendText(text, theeInterState);
        } else if (!kind) {
            const char *prefix = roadPrefixOf(road);
            if (prefix) {
                switch (*prefix) {
                case 'a':
                case 'e':
                case 'f':
                case 'h':
                case 'i':
                case 'l':
                case 'm':
                case 'n':
                case 'o':
                case 'r':
                case 's':
                case 'x':
                    appendText(text, thee);
                    break;
                default:
                    appendText(text, the);
                    break;
                }
            }
            appendRoadPrefix(text, parameters, pvz);
        }
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        short number = roadNumber(road);
        if (number <= 99 || number % 100 == 0)
            appendBritishCardinal(text, !suffix && text->m_isFinal, number);
        else
            appendBritishDigits(text, number, !suffix && text->m_isFinal);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 226:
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
    case 225:
        return appendText(text, emptyText);
    case 249:
        return appendBritishArticle(text, parameters, 0, 1, 0);
    case 247:
        return appendBritishArticle(text, parameters, 0, 0, 2);
    case 232:
        return appendBritishArticle(text, parameters, 0, 0, 3);
    case 231:
        return appendBritishArticle(text, parameters, 0, 0, 8);
    case 227:
        return appendBritishArticle(text, parameters, 2, 0, 3);
    case 230:
        return appendBritishArticle(text, parameters, 2, 0, 1);
    case 248:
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
            return appendBritishCardinal(text, text->m_isFinal, turnSide(parameters) - 4);
        }
        return appendBritishArticle(text, parameters, 0, 0, 1);
    case 246:
        return appendBritishArticle(text, parameters, 0, 0, 4);
    case 244:
        return appendBritishArticle(text, parameters, 0, 0, 5);
    case 245:
        return appendBritishArticle(text, parameters, 0, 0, 6);
    case 243:
        if (turnSide(parameters) == 3) {
            unknownValue(text, zfsEngl, tKeepRl, turnSide(parameters));
            return 0;
        }
    case 242:
    case 241:
        if (turnSide(parameters) == 3)
            return appendText(text, goStraightOn);
        appendText(text, keep);
        return appendBritishArticle(text, parameters, 0, 0, 4);
    case 238:
        if (countOf(parameters) <= 1)
            return appendText(text, nex);
        kind = 1;
        goto ordinal;
    case 239:
        if (countOf(parameters) <= 1)
            return appendText(text, next);
        goto ordinal;
    case 228:
        kind = 1;
    case 240:
    ordinal:
        return appendBritishOrdinal(text, countOf(parameters), kind);
    case 237:
        name = tForDist;
        kind = 1;
        goto whole;
    case 235:
        name = tInDistKm;
    whole:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 236:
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
            appendBritishCardinal(text, 0, distanceOf(parameters));
            return appendText(text, metres);
        case 2:
            appendBritishCardinal(text, 0, distanceOf(parameters));
            appendText(text, kilometer);
            return appendText(text, distanceOf(parameters) == 1 ? emptyText : s);
        case 3:
            appendBritishCardinal(text, 0, distanceOf(parameters));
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
            appendBritishCardinal(text, 0, distanceOf(parameters));
            return appendText(text, yards);
        case 6:
            appendBritishCardinal(text, 0, distanceOf(parameters));
            appendText(text, mile);
            return appendText(text, distanceOf(parameters) == 1 ? emptyText : s);
        }
        unknownValue(text, zfsEngl, name, unitOf(parameters));
        return 0;
    case 234: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, towardS);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 229: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 4))
            words = again;
        return appendText(text, words);
    }
    case 233: {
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
        int isClock = 1;
        if (hour == 0 && minute <= 9) {
            appendText(text, zero);
        } else if (minute == 0 && hour > 12) {
            isClock = 0;
            appendBritishHundreds(text, isFinal, hour);
        } else {
            appendBritishCardinal(text, 0, hour);
        }
        if (minute != 0) {
            if (minute <= 9)
                appendText(text, o);
            appendBritishCardinal(text, isFinal, minute);
        } else if (isClock && second == 0) {
            appendText(text, oClock);
        }
        return appendText(text, s_dayParts[second]);
    }
    case 223:
        return appendBritishCardinal(text, text->m_isFinal, roadNumber(roadOf(parameters)));
    case 224:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        return appendBritishCardinal(text, text->m_isFinal, countOf(parameters));
    }
    rgTrace(s_errorTrace, zfsEnglDTokenDNichtBehandelt, 1751, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
