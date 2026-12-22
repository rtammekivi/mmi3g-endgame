/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char emptyText[] __asm__("s_09471a18");
extern const char pvz[] __asm__("s_094727f0");
extern const char zfsNl[] __asm__("s_094728bc");
extern const char zfsNlDParamNull[] __asm__("s_094728d8");
extern const char zfsParamNull[] __asm__("s_094728f4");
extern const char bestemmingp[] __asm__("s_09472908");
extern const char bestemming[] __asm__("s_09472914");
extern const char tussenstopp[] __asm__("s_09472920");
extern const char tussenstop[] __asm__("s_0947292c");
extern const char tBestemming[] __asm__("s_09472938");
extern const char deBestemmingp[] __asm__("s_09472948");
extern const char deBestemming[] __asm__("s_09472958");
extern const char deTussenstopp[] __asm__("s_09472968");
extern const char deTussenstop[] __asm__("s_09472978");
extern const char hetBestemmingSGebied[] __asm__("s_09472988");
extern const char tBestemmingsgeb[] __asm__("s_094729a4");
extern const char de[] __asm__("s_094729b8");
extern const char snelWeg[] __asm__("s_094729bc");
extern const char europaWeg[] __asm__("s_094729c8");
extern const char rijksWeg[] __asm__("s_094729d4");
extern const char nationaleWeg[] __asm__("s_094729e0");
extern const char dezeWeg[] __asm__("s_094729f0");
extern const char schuin[] __asm__("s_094729fc");
extern const char scherp[] __asm__("s_09472a04");
extern const char midden[] __asm__("s_09472a0c");
extern const char van[] __asm__("s_09472a14");
extern const char tSms[] __asm__("s_09472a18");
extern const char tPrlb[] __asm__("s_09472a20");
extern const char tRlb[] __asm__("s_09472a28");
extern const char tPrl[] __asm__("s_09472a30");
extern const char tRl[] __asm__("s_09472a38");
extern const char rechts[] __asm__("s_09472a40");
extern const char links[] __asm__("s_09472a48");
extern const char tNrlrdb[] __asm__("s_09472a50");
extern const char tRlrdb[] __asm__("s_09472a5c");
extern const char tNrlrd[] __asm__("s_09472a64");
extern const char tRlrd[] __asm__("s_09472a6c");
extern const char rechtdoor[] __asm__("s_09472a74");
extern const char volgende[] __asm__("s_09472a80");
extern const char tEntfKm[] __asm__("s_09472a8c");
extern const char tNaEntfKm[] __asm__("s_09472a98");
extern const char tLetopNaEntf[] __asm__("s_09472aa8");
extern const char letOp[] __asm__("s_09472ab8");
extern const char tNaEntf[] __asm__("s_09472ac0");
extern const char na[] __asm__("s_09472acc");
extern const char meter[] __asm__("s_09472ad0");
extern const char kilometer[] __asm__("s_09472ad8");
extern const char voet[] __asm__("s_09472ae4");
extern const char eenKwart[] __asm__("s_09472aec");
extern const char eenHalve[] __asm__("s_09472af8");
extern const char drieKwart[] __asm__("s_09472b04");
extern const char zfsNlQuarterLuNichtBehandelt[] __asm__("s_09472b14");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09472b3c");
extern const char mijl[] __asm__("s_09472b5c");
extern const char yard[] __asm__("s_09472b64");
extern const char naar[] __asm__("s_09472b6c");
extern const char argumentText[] __asm__("s_09472b74");
extern const char meteen[] __asm__("s_09472b78");
extern const char meteenWeer[] __asm__("s_09472b80");
extern const char opp[] __asm__("s_09472b8c");
extern const char op[] __asm__("s_09472b90");
extern const char inp[] __asm__("s_09472b94");
extern const char in[] __asm__("s_09472b98");
extern const char graag[] __asm__("s_09472b9c");
extern const char uur[] __asm__("s_09472ba4");
extern const char oost[] __asm__("s_09472ba8");
extern const char noord[] __asm__("s_09472bb0");
extern const char west[] __asm__("s_09472bb8");
extern const char zuid[] __asm__("s_09472bc0");
extern const char zfsNlDTokenDNichtBehandelt[] __asm__("s_09472bc8");
extern const char zfsTokenNichtBehandelt[] __asm__("s_09472bf0");

int appendDutchNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082dbdc8");
int appendDutchOrdinal(CSpeechText *text, int value) __asm__("FUN_082dc020");

int appendDutchToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082dc14c");

int appendDutchToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    int hasArticle = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsNlDParamNull, 1141);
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
            return appendText(text, text->m_isFinal ? bestemmingp : bestemming);
        case 2:
        case 4:
            return appendText(text, text->m_isFinal ? tussenstopp : tussenstop);
        }
        unknownValue(text, zfsNl, tBestemming, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 1:
            return appendText(text, text->m_isFinal ? deBestemmingp : deBestemming);
        case 2:
            return appendText(text, text->m_isFinal ? deTussenstopp : deTussenstop);
        case 3:
        case 4:
            return appendText(text, hetBestemmingSGebied);
        }
        unknownValue(text, zfsNl, tBestemmingsgeb, targetKindOf(parameters));
        return 0;
    case 251:
        hasArticle = 1;
    case 252:
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            if (hasArticle)
                appendText(text, de);
            return appendText(text, snelWeg);
        }
        if (isInternationalRoad(road->m_class)) {
            if (hasArticle)
                appendText(text, de);
            return appendText(text, europaWeg);
        }
        if (isFederalRoad(road->m_class)) {
            if (hasArticle)
                appendText(text, de);
            return appendText(text, rijksWeg);
        }
        if (isNationalRoad(road->m_class)) {
            if (hasArticle)
                appendText(text, de);
            return appendText(text, nationaleWeg);
        }
        if (!hasArticle) {
            unknownRoad();
            return 0;
        }
        return appendText(text, dezeWeg);
    case 250: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, 0);
        int isFinal = !suffix && text->m_isFinal;
        appendDutchNumber(text, isFinal, roadNumber(roadOf(parameters)));
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 249:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, schuin);
        case 2:
            return appendText(text, scherp);
        case 3:
            return appendText(text, midden);
        case 4:
            appendText(text, de);
            appendDutchOrdinal(text, laneOf(parameters));
            return appendText(text, van);
        }
        unknownValue(text, zfsNl, tSms, turnSharpness(parameters));
        return 0;
    case 245:
        appendText(text, pvz);
        name = tPrlb;
        goto side;
    case 247:
        name = tRlb;
        goto side;
    case 246:
        appendText(text, pvz);
        name = tPrl;
        goto side;
    case 248:
        name = tRl;
    side:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, rechts);
        case 2:
            return appendText(text, links);
        }
        unknownValue(text, zfsNl, name, turnSide(parameters));
        return 0;
    case 241:
        name = tNrlrdb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 242:
        name = tRlrdb;
        goto direction;
    case 243:
        name = tNrlrd;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 244:
        name = tRlrd;
    direction:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, rechts);
        case 2:
            return appendText(text, links);
        case 3:
            return appendText(text, rechtdoor);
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
            return appendDutchNumber(text, text->m_isFinal, turnSide(parameters) - 4);
        }
        unknownValue(text, zfsNl, name, turnSide(parameters));
        return 0;
    case 239:
        if (countOf(parameters) <= 1)
            return appendText(text, volgende);
    case 240:
        return appendDutchOrdinal(text, countOf(parameters));
    case 238:
        name = tEntfKm;
        hasArticle = 1;
        goto wholeDistance;
    case 236:
        name = tNaEntfKm;
    wholeDistance:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 235:
        name = tLetopNaEntf;
        if (!distanceOf(parameters))
            return appendText(text, letOp);
        goto distance;
    case 237:
        name = tNaEntf;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsNl, name, distanceOf(parameters));
            return 0;
        }
        if (!hasArticle)
            appendText(text, na);
        switch (unitOf(parameters)) {
        case 1:
            appendDutchNumber(text, 0, distanceOf(parameters));
            return appendText(text, meter);
        case 2:
            appendDutchNumber(text, 0, distanceOf(parameters));
            return appendText(text, kilometer);
        case 3:
            appendDutchNumber(text, 0, distanceOf(parameters));
            return appendText(text, voet);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, eenKwart);
                break;
            case 2:
                appendText(text, eenHalve);
                break;
            case 3:
                appendText(text, drieKwart);
                break;
            default:
                rgTrace(s_errorTrace, zfsNlQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, mijl);
        }
        case 4:
            appendDutchNumber(text, 0, distanceOf(parameters));
            return appendText(text, yard);
        case 6:
            appendDutchNumber(text, 0, distanceOf(parameters));
            return appendText(text, mijl);
        }
        unknownValue(text, zfsNl, name, unitOf(parameters));
        return 0;
    case 234: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, naar);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 227:
        return appendText(text, emptyText);
    case 226: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 2))
            words = meteen;
        if (hasPhrase(phrasesOf(parameters), 3))
            words = meteenWeer;
        return appendText(text, words);
    }
    case 233:
        return appendText(text, text->m_isFinal ? opp : op);
    case 232:
        return appendText(text, text->m_isFinal ? inp : in);
    case 231:
        return appendText(text, hasPhrase(phrasesOf(parameters), 1) ? graag : emptyText);
    case 230: {
        char number[4];
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        appendDutchNumber(text, 0, hour);
        appendText(text, uur);
        if (minute != 0)
            return appendDutchNumber(text, text->m_isFinal, minute);
        return appendText(text, emptyText);
    }
    case 229:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, oost);
        case 2:
            return appendText(text, noord);
        case 3:
            return appendText(text, west);
        case 4:
            return appendText(text, zuid);
        }
        break;
    case 228:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        return appendDutchNumber(text, text->m_isFinal, countOf(parameters));
    }
    rgTrace(s_errorTrace, zfsNlDTokenDNichtBehandelt, 1662, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
