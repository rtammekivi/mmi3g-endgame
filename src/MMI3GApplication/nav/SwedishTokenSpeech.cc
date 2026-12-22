/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char emptyText[] __asm__("s_0946ef30");
extern const char zfsS[] __asm__("s_0946fde8");
extern const char zfsSDParamNull[] __asm__("s_0946fe04");
extern const char zfsParamNull[] __asm__("s_0946fe20");
extern const char interims[] __asm__("s_0946fe34");
extern const char maletp[] __asm__("s_0946fe40");
extern const char malet[] __asm__("s_0946fe48");
extern const char tMalet[] __asm__("s_0946fe50");
extern const char omradetFoer[] __asm__("s_0946fe58");
extern const char tMaletOmradet[] __asm__("s_0946fe68");
extern const char motor[] __asm__("s_0946fe78");
extern const char europa[] __asm__("s_0946fe80");
extern const char motorTrafikLeden[] __asm__("s_0946fe88");
extern const char riks[] __asm__("s_0946fe9c");
extern const char national[] __asm__("s_0946fea4");
extern const char vaegenp[] __asm__("s_0946feb0");
extern const char vaegen[] __asm__("s_0946feb8");
extern const char halvt[] __asm__("s_0946fec0");
extern const char direkt[] __asm__("s_0946fec8");
extern const char iMitten[] __asm__("s_0946fed0");
extern const char inPa[] __asm__("s_0946fedc");
extern const char tHmd[] __asm__("s_0946fee4");
extern const char tTillHvb[] __asm__("s_0946feec");
extern const char tHvb[] __asm__("s_0946fef8");
extern const char tTillHv[] __asm__("s_0946ff00");
extern const char tillHoeger[] __asm__("s_0946ff0c");
extern const char tillVaenster[] __asm__("s_0946ff18");
extern const char tHvrf[] __asm__("s_0946ff28");
extern const char hoeger[] __asm__("s_0946ff30");
extern const char vaenster[] __asm__("s_0946ff38");
extern const char raktFram[] __asm__("s_0946ff44");
extern const char tNtillHvrf[] __asm__("s_0946ff50");
extern const char tTillHvrfb[] __asm__("s_0946ff60");
extern const char tTillHvrf[] __asm__("s_0946ff70");
extern const char tIDistKm[] __asm__("s_0946ff7c");
extern const char tEfterDist[] __asm__("s_0946ff88");
extern const char varning[] __asm__("s_0946ff98");
extern const char tOmDist[] __asm__("s_0946ffa4");
extern const char ii[] __asm__("s_0946ffb0");
extern const char efter[] __asm__("s_0946ffb4");
extern const char om[] __asm__("s_0946ffbc");
extern const char meter[] __asm__("s_0946ffc0");
extern const char en[] __asm__("s_0946ffc8");
extern const char kiloMeter[] __asm__("s_0946ffcc");
extern const char fot[] __asm__("s_0946ffd8");
extern const char enn[] __asm__("s_0946ffdc");
extern const char kvarts[] __asm__("s_0946ffe0");
extern const char halv[] __asm__("s_0946ffe8");
extern const char trekvarts[] __asm__("s_0946fff0");
extern const char zfsSQuarterLuNichtBehandelt[] __asm__("s_0946fffc");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09470020");
extern const char mile[] __asm__("s_09470040");
extern const char yards[] __asm__("s_09470048");
extern const char enMile[] __asm__("s_09470050");
extern const char miles[] __asm__("s_09470058");
extern const char mot[] __asm__("s_09470060");
extern const char argumentText[] __asm__("s_09470068");
extern const char naestaAv[] __asm__("s_0947006c");
extern const char fartp[] __asm__("s_09470078");
extern const char fart[] __asm__("s_09470080");
extern const char avFartenp[] __asm__("s_09470088");
extern const char igen[] __asm__("s_09470094");
extern const char taAv[] __asm__("s_0947009c");
extern const char tasSedanAv[] __asm__("s_094700a4");
extern const char tajGeNastAv[] __asm__("s_094700b4");
extern const char sedan[] __asm__("s_094700c4");
extern const char geNast[] __asm__("s_094700cc");
extern const char och[] __asm__("s_094700d8");
extern const char vaendp[] __asm__("s_094700dc");
extern const char vaend[] __asm__("s_094700e4");
extern const char nattsp[] __asm__("s_094700ec");
extern const char natts[] __asm__("s_094700f4");
extern const char trafikp[] __asm__("s_094700fc");
extern const char trafik[] __asm__("s_09470104");
extern const char noll[] __asm__("s_0947010c");
extern const char oest[] __asm__("s_09470118");
extern const char nord[] __asm__("s_09470120");
extern const char vaest[] __asm__("s_09470128");
extern const char syd[] __asm__("s_09470130");
extern const char cdEn[] __asm__("s_09470134");
extern const char cd[] __asm__("s_0947013c");
extern const char zfsSDTokenDNichtBehandelt[] __asm__("s_09470140");
extern const char zfsTokenNichtBehandelt[] __asm__("s_09470168");

int appendSwedishNumber(CSpeechText *text, int isFinal, int value, int isJoined) __asm__("FUN_082d8c68");
int appendSwedishOrdinal(CSpeechText *text, int value, int isDefinite) __asm__("FUN_082d8e8c");

short appendSwedishToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082d8fa8");

static inline int speakSwedishToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    text->m_isNumberJoined = 1;
    int kind = 0;
    const char *name = 0;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsSDParamNull, 1151);
        speechError(3, zfsParamNull);
        return 0;
    }
    switch (token) {
    case 255:
        return appendText(text, emptyText);
    case 254:
        switch (targetKindOf(parameters)) {
        case 2:
        case 4:
            appendText(text, interims);
        case 1:
        case 3:
            return appendText(text, text->m_isFinal ? maletp : malet);
        }
        unknownValue(text, zfsS, tMalet, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 2:
            appendText(text, interims);
        case 1:
        goal:
            return appendText(text, text->m_isFinal ? maletp : malet);
        case 3:
        case 4:
            appendText(text, omradetFoer);
            goto goal;
        }
        unknownValue(text, zfsS, tMaletOmradet, targetKindOf(parameters));
        return 0;
    case 250:
        kind = 1;
    case 251:
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            appendText(text, motor);
        } else if (isInternationalRoad(road->m_class)) {
            appendText(text, europa);
        } else if (isExpressway(road->m_class)) {
            return appendText(text, motorTrafikLeden);
        } else if (isFederalRoad(road->m_class)) {
            appendText(text, riks);
        } else if (isNationalRoad(road->m_class)) {
            appendText(text, national);
        } else if (!kind) {
            unknownRoad();
            return 0;
        }
        return appendText(text, text->m_isFinal ? vaegenp : vaegen);
    case 252:
        return appendText(text, emptyText);
    case 249: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, 0);
        int isFinal = !suffix && text->m_isFinal;
        appendSwedishNumber(text, isFinal, roadNumber(roadOf(parameters)), 0);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 248:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, halvt);
        case 2:
            return appendText(text, direkt);
        case 3:
            return appendText(text, iMitten);
        case 4:
            appendText(text, inPa);
            return appendSwedishOrdinal(text, laneOf(parameters), 0);
        }
        unknownValue(text, zfsS, tHmd, turnSharpness(parameters));
        return 0;
    case 244:
        name = tTillHvb;
        goto towards;
    case 246:
        name = tHvb;
        goto side;
    case 245:
        name = tTillHv;
    towards:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, tillHoeger);
        case 2:
            return appendText(text, tillVaenster);
        }
        unknownValue(text, zfsS, name, turnSide(parameters));
        return 0;
    case 247:
        name = tHvrf;
    side:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, hoeger);
        case 2:
            return appendText(text, vaenster);
        case 3:
            return appendText(text, raktFram);
        }
        unknownValue(text, zfsS, name, turnSide(parameters));
        return 0;
    case 241:
        name = tNtillHvrf;
    case 240:
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 242:
        name = tTillHvrfb;
        goto direction;
    case 243:
        name = tTillHvrf;
    direction:
        switch (turnSide(parameters)) {
        case 1:
        case 2:
            goto towards;
        case 3:
            return appendText(text, raktFram);
        }
        unknownValue(text, zfsS, name, turnSide(parameters));
        return 0;
    case 235:
        name = tIDistKm;
        kind = 1;
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 236:
        name = tEfterDist;
        kind = 2;
        goto distance;
    case 234:
        return appendText(text, !distanceOf(parameters) ? varning : emptyText);
    case 237:
        name = tOmDist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsS, name, distanceOf(parameters));
            return 0;
        }
        switch (kind) {
        case 1:
            appendText(text, ii);
            break;
        case 2:
            appendText(text, efter);
            break;
        default:
            appendText(text, om);
        }
        switch (unitOf(parameters)) {
        case 1:
            appendSwedishNumber(text, 0, distanceOf(parameters), 1);
            return appendText(text, meter);
        case 2:
            if (distanceOf(parameters) == 1)
                appendText(text, en);
            else
                appendSwedishNumber(text, 0, distanceOf(parameters), 1);
            return appendText(text, kiloMeter);
        case 3:
            appendSwedishNumber(text, 0, distanceOf(parameters), 1);
            return appendText(text, fot);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            appendText(text, enn);
            switch (quarters) {
            case 1:
                appendText(text, kvarts);
                break;
            case 2:
                appendText(text, halv);
                break;
            case 3:
                appendText(text, trekvarts);
                break;
            default:
                rgTrace(s_errorTrace, zfsSQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, mile);
        }
        case 4:
            appendSwedishNumber(text, 0, distanceOf(parameters), 1);
            return appendText(text, yards);
        case 6:
            if (distanceOf(parameters) == 1)
                return appendText(text, enMile);
            appendSwedishNumber(text, 0, distanceOf(parameters), 1);
            return appendText(text, miles);
        }
        unknownValue(text, zfsS, name, unitOf(parameters));
        return 0;
    case 233: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, mot);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 238:
        if (countOf(parameters) <= 1) {
            appendText(text, naestaAv);
            return appendText(text, text->m_isFinal ? fartp : fart);
        }
        appendSwedishOrdinal(text, countOf(parameters), 1);
        return appendText(text, avFartenp);
    case 239:
        return appendSwedishOrdinal(text, countOf(parameters), 1);
    case 232: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 0))
            words = igen;
        return appendText(text, words);
    }
    case 230: {
        const char *words = taAv;
        if (hasPhrase(phrasesOf(parameters), 1))
            words = tasSedanAv;
        else if (hasPhrase(phrasesOf(parameters), 2))
            words = tajGeNastAv;
        return appendText(text, words);
    }
    case 231: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 1))
            words = sedan;
        else if (hasPhrase(phrasesOf(parameters), 2))
            words = geNast;
        return appendText(text, words);
    }
    case 222: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 3))
            words = och;
        return appendText(text, words);
    }
    case 229:
        return appendText(text, text->m_isFinal ? vaendp : vaend);
    case 227:
        return appendText(text, text->m_isFinal ? nattsp : natts);
    case 226:
        return appendText(text, text->m_isFinal ? trafikp : trafik);
    case 228: {
        short hour;
        short minute;
        short second;
        char number[4];
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        appendSwedishNumber(text, text->m_isFinal && minute == 0, hour, 0);
        if (minute != 0) {
            if (minute <= 9)
                appendText(text, noll);
            else
                appendText(text, och);
            return appendSwedishNumber(text, text->m_isFinal, minute, 0);
        }
        return appendText(text, emptyText);
    }
    case 225:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, oest);
        case 2:
            return appendText(text, nord);
        case 3:
            return appendText(text, vaest);
        case 4:
            return appendText(text, syd);
        }
        break;
    case 224:
        if (countOf(parameters) <= 0)
            return appendText(text, cdEn);
        appendText(text, cd);
        return appendSwedishNumber(text, text->m_isFinal, countOf(parameters), 0);
    case 223:
        return appendText(text, emptyText);
    }
    rgTrace(s_errorTrace, zfsSDTokenDNichtBehandelt, 1760, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}

short appendSwedishToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    return speakSwedishToken(text, token, parameters);
}
