/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char emptyText[] __asm__("s_0946d890");
extern const char sifir[] __asm__("s_0946d91c");
extern const char sonra[] __asm__("s_0946e6b0");
extern const char pvz[] __asm__("s_0946ea78");
extern const char zfsTur[] __asm__("s_0946eb0c");
extern const char zfsTurDParamNull[] __asm__("s_0946eb28");
extern const char zfsParamNull[] __asm__("s_0946eb44");
extern const char sagj[] __asm__("s_0946eb58");
extern const char sol[] __asm__("s_0946eb60");
extern const char tSagsol[] __asm__("s_0946eb64");
extern const char sagdan[] __asm__("s_0946eb70");
extern const char soldan[] __asm__("s_0946eb78");
extern const char tSasoan[] __asm__("s_0946eb80");
extern const char tHotSaso[] __asm__("s_0946eb8c");
extern const char yariim[] __asm__("s_0946eb98");
extern const char keskin[] __asm__("s_0946eba0");
extern const char sokagja[] __asm__("s_0946eba8");
extern const char tSaso[] __asm__("s_0946ebb4");
extern const char sagjap[] __asm__("s_0946ebbc");
extern const char sagja[] __asm__("s_0946ebc4");
extern const char solap[] __asm__("s_0946ebcc");
extern const char sola[] __asm__("s_0946ebd4");
extern const char tRlgViakreisel[] __asm__("s_0946ebdc");
extern const char tUzakliik[] __asm__("s_0946ebf0");
extern const char tUzakliikSonra[] __asm__("s_0946ebfc");
extern const char metre[] __asm__("s_0946ec10");
extern const char kiloMetre[] __asm__("s_0946ec18");
extern const char ayak[] __asm__("s_0946ec24");
extern const char cjeyrek[] __asm__("s_0946ec2c");
extern const char uecCjeyrek[] __asm__("s_0946ec34");
extern const char zfsTurQuarterLuNichtBehandelt[] __asm__("s_0946ec40");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_0946ec68");
extern const char mil[] __asm__("s_0946ec88");
extern const char yarda[] __asm__("s_0946ec8c");
extern const char oto[] __asm__("s_0946ec94");
extern const char avrupa[] __asm__("s_0946ec98");
extern const char ekspres[] __asm__("s_0946eca0");
extern const char devlet[] __asm__("s_0946eca8");
extern const char yolunu[] __asm__("s_0946ecb0");
extern const char yoluna[] __asm__("s_0946ecb8");
extern const char yolu[] __asm__("s_0946ecc0");
extern const char yola[] __asm__("s_0946ecc8");
extern const char yariiHedefp[] __asm__("s_0946ecd0");
extern const char hedefiniz[] __asm__("s_0946ece0");
extern const char tHedefiniz[] __asm__("s_0946ecec");
extern const char yarii[] __asm__("s_0946ecf8");
extern const char hedef[] __asm__("s_0946ed00");
extern const char hedefBoelgeye[] __asm__("s_0946ed08");
extern const char tHedef[] __asm__("s_0946ed18");
extern const char yariiHedefe[] __asm__("s_0946ed20");
extern const char hedefinize[] __asm__("s_0946ed30");
extern const char tHedefinize[] __asm__("s_0946ed3c");
extern const char numaralii[] __asm__("s_0946ed4c");
extern const char zfsTurDTokenDNichtBehandelt[] __asm__("s_0946ed58");
extern const char zfsTokenNichtBehandelt[] __asm__("s_0946ed80");

int appendTurkishNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082d77c8");
int appendTurkishOrdinal(CSpeechText *text, int value, int form) __asm__("FUN_082d793c");

int appendTurkishToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082d7a4c");

int appendTurkishToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    short ending = 0;
    const char *name;
    const char *suffix;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsTurDParamNull, 908);
        speechError(3, zfsParamNull);
        return 0;
    }
    switch (token) {
    case 255:
        return appendText(text, emptyText);
    case 247:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, sagj);
        case 2:
            return appendText(text, sol);
        }
        unknownValue(text, zfsTur, tSagsol, turnSide(parameters));
        return 0;
    case 244:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, sagdan);
        case 2:
            return appendText(text, soldan);
        }
        unknownValue(text, zfsTur, tSasoan, turnSide(parameters));
        return 0;
    case 245:
        name = tHotSaso;
        switch (turnSharpness(parameters)) {
        case 1:
            appendText(text, yariim);
            break;
        case 2:
            appendText(text, keskin);
            break;
        case 3:
            appendTurkishOrdinal(text, 2, 0);
            appendText(text, sokagja);
            break;
        case 4:
            appendTurkishOrdinal(text, laneOf(parameters), 0);
            appendText(text, sokagja);
            break;
        }
        goto side;
    case 246:
        name = tSaso;
    side:
        switch (turnSide(parameters)) {
        case 1:
            if (text->m_isFinal)
                return appendText(text, sagjap);
            return appendText(text, sagja);
        case 2:
            if (text->m_isFinal)
                return appendText(text, solap);
            return appendText(text, sola);
        }
        unknownValue(text, zfsTur, name, turnSide(parameters));
        return 0;
    case 248:
        unknownValue(text, zfsTur, tRlgViakreisel, turnSide(parameters));
        return 0;
    case 239:
        return appendTurkishOrdinal(text, countOf(parameters), 0);
    case 240:
        return appendTurkishOrdinal(text, countOf(parameters), 1);
    case 242:
        suffix = emptyText;
        name = tUzakliik;
        goto distance;
    case 243:
        name = tUzakliikSonra;
        suffix = sonra;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsTur, name, distanceOf(parameters));
            return 0;
        }
        switch (unitOf(parameters)) {
        case 1:
            appendTurkishNumber(text, 0, distanceOf(parameters));
            appendText(text, metre);
            return appendText(text, suffix);
        case 2:
            appendTurkishNumber(text, 0, distanceOf(parameters));
            appendText(text, kiloMetre);
            return appendText(text, suffix);
        case 3:
            appendTurkishNumber(text, 0, distanceOf(parameters));
            appendText(text, ayak);
            return appendText(text, suffix);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, cjeyrek);
                break;
            case 2:
                appendText(text, yariim);
                break;
            case 3:
                appendText(text, uecCjeyrek);
                break;
            default:
                rgTrace(s_errorTrace, zfsTurQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            appendText(text, mil);
            return appendText(text, suffix);
        }
        case 4:
            appendTurkishNumber(text, 0, distanceOf(parameters));
            appendText(text, yarda);
            return appendText(text, suffix);
        case 6:
            appendTurkishNumber(text, 0, distanceOf(parameters));
            appendText(text, mil);
            return appendText(text, suffix);
        }
        unknownValue(text, zfsTur, name, unitOf(parameters));
        return 0;
    case 249: {
        road = roadOf(parameters);
        suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, pvz);
        int isFinal = !suffix && text->m_isFinal;
        appendTurkishNumber(text, isFinal, roadNumber(roadOf(parameters)));
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 250:
        ending = 1;
    case 251: {
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            appendText(text, oto);
            ending += 2;
        } else if (isInternationalRoad(road->m_class)) {
            appendText(text, avrupa);
        } else if (isExpressway(road->m_class)) {
            appendText(text, ekspres);
            ending += 2;
        } else if (isFederalRoad(road->m_class)) {
            appendText(text, devlet);
        } else if (isNationalRoad(road->m_class)) {
            appendText(text, devlet);
        } else {
            ending += 2;
        }
        switch (ending) {
        case 0:
            return appendText(text, yolunu);
        case 1:
            return appendText(text, yoluna);
        case 2:
            return appendText(text, yolu);
        case 3:
            return appendText(text, yola);
        }
        return appendText(text, yola);
    }
    case 252:
        switch (targetKindOf(parameters)) {
        case 2:
        case 4:
            return appendText(text, yariiHedefp);
        case 1:
        case 3:
            return appendText(text, hedefiniz);
        }
        unknownValue(text, zfsTur, tHedefiniz, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 2:
            appendText(text, yarii);
        case 1:
            return appendText(text, hedef);
        case 3:
        case 4:
            return appendText(text, hedefBoelgeye);
        }
        unknownValue(text, zfsTur, tHedef, targetKindOf(parameters));
        return 0;
    case 254:
        switch (targetKindOf(parameters)) {
        case 2:
            return appendText(text, yariiHedefe);
        case 1:
            return appendText(text, hedefinize);
        case 3:
        case 4:
            return appendText(text, hedefBoelgeye);
        }
        unknownValue(text, zfsTur, tHedefinize, targetKindOf(parameters));
        return 0;
    case 241: {
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (hour == 0 && minute == 0)
            hour = 24;
        if (hour <= 9)
            appendText(text, sifir);
        int result = appendTurkishNumber(text, text->m_isFinal && minute == 0, hour);
        if (minute != 0) {
            appendText(text, pvz);
            if (minute <= 9)
                appendText(text, sifir);
            return appendTurkishNumber(text, text->m_isFinal, minute);
        }
        return result;
    }
    case 237:
        return appendText(text, emptyText);
    case 238:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        appendTurkishNumber(text, 0, countOf(parameters));
        return appendText(text, numaralii);
    }
    rgTrace(s_errorTrace, zfsTurDTokenDNichtBehandelt, 1271, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
