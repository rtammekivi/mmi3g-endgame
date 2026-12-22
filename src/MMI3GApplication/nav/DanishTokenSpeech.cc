/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char nul[] __asm__("s_0947891c");
extern const char emptyText[] __asm__("s_0947898c");
extern const char zfsDk[] __asm__("s_09479a10");
extern const char zfsDkDParamNull[] __asm__("s_09479a20");
extern const char zfsParamNull[] __asm__("s_09479a3c");
extern const char opholdsstedet[] __asm__("s_09479a50");
extern const char rejseMalet[] __asm__("s_09479a60");
extern const char tRejsemalet[] __asm__("s_09479a70");
extern const char rejseMalsOmradet[] __asm__("s_09479a80");
extern const char tRejsemaletOmradet[] __asm__("s_09479a98");
extern const char motor[] __asm__("s_09479ab0");
extern const char europa[] __asm__("s_09479ab8");
extern const char motorTrafik[] __asm__("s_09479ac0");
extern const char hoved[] __asm__("s_09479ad0");
extern const char national[] __asm__("s_09479ad8");
extern const char vejenp[] __asm__("s_09479ae4");
extern const char vejen[] __asm__("s_09479aec");
extern const char vej[] __asm__("s_09479af4");
extern const char pvz[] __asm__("s_09479af8");
extern const char pnz[] __asm__("s_09479afc");
extern const char skrat[] __asm__("s_09479b00");
extern const char skarpt[] __asm__("s_09479b08");
extern const char indAd[] __asm__("s_09479b10");
extern const char til[] __asm__("s_09479b18");
extern const char hoejre[] __asm__("s_09479b1c");
extern const char venstre[] __asm__("s_09479b24");
extern const char lmsTilHvDirection[] __asm__("s_09479b2c");
extern const char naeste[] __asm__("s_09479b44");
extern const char tOmDist[] __asm__("s_09479b4c");
extern const char efter[] __asm__("s_09479b58");
extern const char om[] __asm__("s_09479b60");
extern const char meter[] __asm__("s_09479b64");
extern const char en[] __asm__("s_09479b6c");
extern const char kiloMeter[] __asm__("s_09479b70");
extern const char fod[] __asm__("s_09479b7c");
extern const char enKvart[] __asm__("s_09479b80");
extern const char enHalv[] __asm__("s_09479b8c");
extern const char trekvart[] __asm__("s_09479b98");
extern const char zfsDkQuarterLuNichtBehandelt[] __asm__("s_09479ba4");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09479bcc");
extern const char mil[] __asm__("s_09479bec");
extern const char yards[] __asm__("s_09479bf0");
extern const char enMil[] __asm__("s_09479bf8");
extern const char tEfterDist[] __asm__("s_09479c00");
extern const char tDistKm[] __asm__("s_09479c10");
extern const char pasPa[] __asm__("s_09479c1c");
extern const char mod[] __asm__("s_09479c2c");
extern const char argumentText[] __asm__("s_09479c34");
extern const char nup[] __asm__("s_09479c38");
extern const char nu[] __asm__("s_09479c3c");
extern const char og[] __asm__("s_09479c40");
extern const char igen[] __asm__("s_09479c44");
extern const char sa[] __asm__("s_09479c4c");
extern const char straks[] __asm__("s_09479c50");
extern const char klokken[] __asm__("s_09479c58");
extern const char pvzPvz[] __asm__("s_09479c60");
extern const char oest[] __asm__("s_09479c68");
extern const char nord[] __asm__("s_09479c70");
extern const char vest[] __asm__("s_09479c78");
extern const char syd[] __asm__("s_09479c80");
extern const char zfsDkDTokenDNichtBehandelt[] __asm__("s_09479c84");
extern const char zfsTokenNichtBehandelt[] __asm__("s_09479cac");

int appendDanishNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082e3ee0");
int appendDanishOrdinal(CSpeechText *text, int value) __asm__("FUN_082e40e0");

int appendDanishToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082e412c");

int appendDanishToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsDkDParamNull, 888);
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
            return appendText(text, opholdsstedet);
        case 1:
        case 3:
            return appendText(text, rejseMalet);
        }
        unknownValue(text, zfsDk, tRejsemalet, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 2:
            return appendText(text, opholdsstedet);
        case 3:
        case 4:
            return appendText(text, rejseMalsOmradet);
        case 1:
            return appendText(text, rejseMalet);
        }
        unknownValue(text, zfsDk, tRejsemaletOmradet, targetKindOf(parameters));
        return 0;
    case 251:
        kind = 1;
    case 252:
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            appendText(text, motor);
        } else if (isInternationalRoad(road->m_class)) {
            appendText(text, europa);
        } else if (isExpressway(road->m_class)) {
            appendText(text, motorTrafik);
        } else if (isFederalRoad(road->m_class)) {
            appendText(text, hoved);
        } else if (isNationalRoad(road->m_class)) {
            appendText(text, national);
        } else if (!kind) {
            unknownRoad();
            return 0;
        }
        if (text->m_isFinal)
            return appendText(text, vejenp);
        if (kind)
            return appendText(text, vejen);
        return appendText(text, vej);
    case 250: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendText(text, pvz);
        appendRoadPrefix(text, parameters, 0);
        appendText(text, pvz);
        int isFinal = !suffix && text->m_isFinal;
        appendDanishNumber(text, isFinal, roadNumber(roadOf(parameters)));
        appendRoadSuffix(text, suffix);
        if (suffix && !text->m_isFinal)
            appendText(text, pnz);
        return appendText(text, emptyText);
    }
    case 248:
        if (!turnSide(parameters))
            return appendText(text, emptyText);
    case 247:
        kind = 1;
        goto sharpness;
    case 232:
        kind = 2;
    sharpness:
        switch (turnSharpness(parameters)) {
        case 0:
            appendText(text, emptyText);
            break;
        case 1:
            appendText(text, skrat);
            break;
        case 2:
            appendText(text, skarpt);
            break;
        case 3:
            appendText(text, emptyText);
            break;
        case 4:
            appendText(text, indAd);
            appendDanishOrdinal(text, laneOf(parameters));
            appendText(text, vej);
            break;
        }
    case 249:
        if (kind == 2)
            return appendText(text, emptyText);
        appendText(text, til);
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, hoejre);
        case 2:
            return appendText(text, venstre);
        }
        speechRangeError(text, zfsDk, lmsTilHvDirection, turnSide(parameters));
        return 0;
    case 246:
        return appendDanishOrdinal(text, countOf(parameters));
    case 245:
        if (countOf(parameters) <= 1)
            return appendText(text, naeste);
        return appendDanishOrdinal(text, countOf(parameters));
    case 244:
        name = tOmDist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsDk, name, distanceOf(parameters));
            return 0;
        }
        switch (kind) {
        case 1:
            break;
        case 2:
            appendText(text, efter);
            break;
        default:
            appendText(text, om);
        }
        switch (unitOf(parameters)) {
        case 1:
            appendDanishNumber(text, 0, distanceOf(parameters));
            return appendText(text, meter);
        case 2:
            if (distanceOf(parameters) == 1)
                appendText(text, en);
            else
                appendDanishNumber(text, 0, distanceOf(parameters));
            return appendText(text, kiloMeter);
        case 3:
            appendDanishNumber(text, 0, distanceOf(parameters));
            return appendText(text, fod);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, enKvart);
                break;
            case 2:
                appendText(text, enHalv);
                break;
            case 3:
                appendText(text, trekvart);
                break;
            default:
                rgTrace(s_errorTrace, zfsDkQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, mil);
        }
        case 4:
            appendDanishNumber(text, 0, distanceOf(parameters));
            return appendText(text, yards);
        case 6:
            if (distanceOf(parameters) == 1)
                return appendText(text, enMil);
            appendDanishNumber(text, 0, distanceOf(parameters));
            return appendText(text, mil);
        }
        unknownValue(text, zfsDk, name, unitOf(parameters));
        return 0;
    case 243:
        name = tEfterDist;
        kind = 2;
        goto distance;
    case 242:
        name = tDistKm;
        kind = 1;
        if (isWholeDistance(parameters))
            goto distance;
        return appendText(text, emptyText);
    case 241:
        return appendText(text, !distanceOf(parameters) ? pasPa : emptyText);
    case 240: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, mod);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 230:
        return appendText(text, text->m_isFinal ? nup : nu);
    case 233: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 3))
            words = og;
        return appendText(text, words);
    }
    case 239: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 0))
            words = igen;
        return appendText(text, words);
    }
    case 238: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 1))
            words = sa;
        else if (hasPhrase(phrasesOf(parameters), 2))
            words = straks;
        return appendText(text, words);
    }
    case 231: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 2))
            words = straks;
        return appendText(text, words);
    }
    case 237: {
        short hour;
        short minute;
        short second;
        char number[4];
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        appendText(text, klokken);
        appendDanishNumber(text, text->m_isFinal && minute == 0, hour);
        if (minute != 0) {
            appendText(text, pvzPvz);
            if (minute <= 9)
                appendText(text, nul);
            return appendDanishNumber(text, text->m_isFinal, minute);
        }
        return appendText(text, emptyText);
    }
    case 236:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, oest);
        case 2:
            return appendText(text, nord);
        case 3:
            return appendText(text, vest);
        case 4:
            return appendText(text, syd);
        }
        break;
    case 235:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        return appendDanishNumber(text, text->m_isFinal, countOf(parameters));
    case 234:
        return appendText(text, emptyText);
    }
    rgTrace(s_errorTrace, zfsDkDTokenDNichtBehandelt, 1402, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
