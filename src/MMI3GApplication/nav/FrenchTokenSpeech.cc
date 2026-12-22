/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char un[] __asm__("s_0947595c");
extern const char emptyText[] __asm__("s_09475ab8");
extern const char une[] __asm__("s_09476bac");
extern const char zfsF[] __asm__("s_09476c78");
extern const char zfsFDParamNull[] __asm__("s_09476c94");
extern const char zfsParamNull[] __asm__("s_09476cb0");
extern const char tVotreDest[] __asm__("s_09476cc4");
extern const char tVotreDestsect[] __asm__("s_09476cd4");
extern const char leSecteurDe[] __asm__("s_09476ce8");
extern const char votreDestina[] __asm__("s_09476cf8");
extern const char tionp[] __asm__("s_09476d08");
extern const char tion[] __asm__("s_09476d10");
extern const char votreDestinaTionIntermediaire[] __asm__("s_09476d18");
extern const char lAutoroute[] __asm__("s_09476d3c");
extern const char laRouteEuropeenne[] __asm__("s_09476d48");
extern const char laRouteNationale[] __asm__("s_09476d5c");
extern const char laRoutep[] __asm__("s_09476d70");
extern const char laRoute[] __asm__("s_09476d7c");
extern const char lA[] __asm__("s_09476d88");
extern const char lE[] __asm__("s_09476d8c");
extern const char la[] __asm__("s_09476d90");
extern const char legereMent[] __asm__("s_09476d94");
extern const char forteMent[] __asm__("s_09476da4");
extern const char normaleMent[] __asm__("s_09476db4");
extern const char dansLa[] __asm__("s_09476dc4");
extern const char rue[] __asm__("s_09476dcc");
extern const char tLnf[] __asm__("s_09476dd0");
extern const char tDgb[] __asm__("s_09476dd8");
extern const char tDg[] __asm__("s_09476de0");
extern const char aDroite[] __asm__("s_09476de8");
extern const char aGauche[] __asm__("s_09476df4");
extern const char tNdgtdb[] __asm__("s_09476e00");
extern const char tDgtdb[] __asm__("s_09476e0c");
extern const char tNdgtd[] __asm__("s_09476e14");
extern const char tDgtd[] __asm__("s_09476e1c");
extern const char toutDroit[] __asm__("s_09476e24");
extern const char prochaine[] __asm__("s_09476e30");
extern const char tPendantDist[] __asm__("s_09476e3c");
extern const char tPendantDistKm[] __asm__("s_09476e4c");
extern const char tADistKm[] __asm__("s_09476e60");
extern const char tAttentionADistUn[] __asm__("s_09476e6c");
extern const char tAttentionADistUne[] __asm__("s_09476e84");
extern const char tAttentionADist[] __asm__("s_09476e9c");
extern const char attention[] __asm__("s_09476eb0");
extern const char tADist[] __asm__("s_09476ebc");
extern const char pendant[] __asm__("s_09476ec8");
extern const char aa[] __asm__("s_09476ed0");
extern const char metres[] __asm__("s_09476ed4");
extern const char kilometre[] __asm__("s_09476edc");
extern const char pieds[] __asm__("s_09476ee8");
extern const char unQuartDe[] __asm__("s_09476ef0");
extern const char unDemi[] __asm__("s_09476f00");
extern const char troisQuartDe[] __asm__("s_09476f0c");
extern const char zfsFQuarterLuNichtBehandelt[] __asm__("s_09476f24");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09476f48");
extern const char mile[] __asm__("s_09476f68");
extern const char yards[] __asm__("s_09476f70");
extern const char direcTion[] __asm__("s_09476f78");
extern const char argumentText[] __asm__("s_09476f88");
extern const char aussitot[] __asm__("s_09476f8c");
extern const char aussitotEncore[] __asm__("s_09476f98");
extern const char heures[] __asm__("s_09476fa8");
extern const char heuresp[] __asm__("s_09476fb0");
extern const char unep[] __asm__("s_09476fb8");
extern const char est[] __asm__("s_09476fc4");
extern const char nord[] __asm__("s_09476fcc");
extern const char ouest[] __asm__("s_09476fd4");
extern const char sud[] __asm__("s_09476fdc");
extern const char tournez[] __asm__("s_09476fe0");
extern const char prenez[] __asm__("s_09476fe8");
extern const char navigaTionp[] __asm__("s_09476ff0");
extern const char navigaTion[] __asm__("s_09477000");
extern const char zfsFDTokenDNichtBehandelt[] __asm__("s_09477010");
extern const char zfsTokenNichtBehandelt[] __asm__("s_09477038");

int appendFrenchNumber(CSpeechText *text, int isFinal, int value, int gender) __asm__("FUN_082e091c");
int appendFrenchOrdinal(CSpeechText *text, int value) __asm__("FUN_082e0d7c");
int appendFrenchHours(CSpeechText *text, int value) __asm__("FUN_082e08d4");
int roadPrefixText(char *prefix, int size, CSpeechText *text, const SSpeechParameters *parameters) __asm__("FUN_082ac574");

int appendFrenchToken(CSpeechText *text, int token, SSpeechParameters *parameters) __asm__("FUN_082e0eb0");

int appendFrenchToken(CSpeechText *text, int token, SSpeechParameters *parameters)
{
    short kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsFDParamNull, 1141);
        speechError(3, zfsParamNull);
        return 0;
    }
    switch (token) {
    case 255:
        return appendText(text, emptyText);
    case 254:
        name = tVotreDest;
        kind = targetKindOf(parameters);
        goto destination;
    case 253:
        kind = targetKindOf(parameters);
        if (kind == 3 || kind == 4)
            kind = -1;
        name = tVotreDestsect;
    destination:
        switch (kind) {
        case -1:
            appendText(text, leSecteurDe);
        case 1:
        case 3:
            appendText(text, votreDestina);
            return appendText(text, text->m_isFinal ? tionp : tion);
        case 2:
        case 4:
            return appendText(text, votreDestinaTionIntermediaire);
        }
        unknownValue(text, zfsF, name, kind);
        return 0;
    case 251:
        kind = 1;
    case 252:
        road = roadOf(parameters);
        if (isMotorway(road->m_class))
            return appendText(text, lAutoroute);
        if (isInternationalRoad(road->m_class))
            return appendText(text, laRouteEuropeenne);
        if (isNationalRoad(road->m_class))
            return appendText(text, laRouteNationale);
        if (!kind) {
            unknownRoad();
            return 0;
        }
        return appendText(text, text->m_isFinal ? laRoutep : laRoute);
    case 250: {
        char number[20];
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        if (roadPrefixText(number, 20, text, parameters)) {
            const char *prefix = number;
            switch (*prefix) {
            case 'a':
            case 'A':
                appendText(text, lA);
                prefix++;
                break;
            case 'e':
            case 'E':
                appendText(text, lE);
                prefix++;
                break;
            default:
                appendText(text, la);
            }
            while (*prefix == ' ')
                prefix++;
            if (*prefix)
                appendText(text, prefix);
        } else {
            appendText(text, la);
            appendRoadPrefix(text, parameters, 0);
        }
        int isFinal = !suffix && text->m_isFinal;
        appendFrenchNumber(text, isFinal, roadNumber(roadOf(parameters)), 0);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 249:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, legereMent);
        case 2:
            return appendText(text, forteMent);
        case 3:
            return appendText(text, normaleMent);
        case 4:
            appendText(text, dansLa);
            appendFrenchOrdinal(text, laneOf(parameters));
            return appendText(text, rue);
        }
        unknownValue(text, zfsF, tLnf, turnSharpness(parameters));
        return 0;
    case 247:
        name = tDgb;
        goto side;
    case 248:
        name = tDg;
    side:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, aDroite);
        case 2:
            return appendText(text, aGauche);
        }
        unknownValue(text, zfsF, name, turnSide(parameters));
        return 0;
    case 243:
        name = tNdgtdb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 244:
        name = tDgtdb;
        goto direction;
    case 245:
        name = tNdgtd;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 246:
        name = tDgtd;
    direction:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, aDroite);
        case 2:
            return appendText(text, aGauche);
        case 3:
            return appendText(text, toutDroit);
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
            return appendFrenchHours(text, turnSide(parameters) - 4);
        }
        unknownValue(text, zfsF, name, turnSide(parameters));
        return 0;
    case 241:
        if (countOf(parameters) <= 1)
            return appendText(text, prochaine);
    case 242:
        return appendFrenchOrdinal(text, countOf(parameters));
    case 235:
        name = tPendantDist;
        kind = 1;
        goto distance;
    case 236:
        name = tPendantDistKm;
        kind = 1;
        goto wholeDistance;
    case 239:
        name = tADistKm;
    wholeDistance:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 237:
        name = tAttentionADistUn;
        kind = 2;
        goto attention;
    case 226:
        name = tAttentionADistUne;
        kind = 3;
        goto attention;
    case 238:
        name = tAttentionADist;
    attention:
        if (!distanceOf(parameters))
            return appendText(text, attention);
        goto distance;
    case 240:
        name = tADist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsF, name, distanceOf(parameters));
            return 0;
        }
        appendText(text, kind == 1 ? pendant : aa);
        switch (unitOf(parameters)) {
        case 1:
            appendFrenchNumber(text, 0, distanceOf(parameters), 1);
            appendText(text, metres);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        case 2:
            appendFrenchNumber(text, 0, distanceOf(parameters), 1);
            appendText(text, kilometre);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        case 3:
            appendFrenchNumber(text, 0, distanceOf(parameters), 1);
            appendText(text, pieds);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, unQuartDe);
                break;
            case 2:
                appendText(text, unDemi);
                break;
            case 3:
                appendText(text, troisQuartDe);
                break;
            default:
                rgTrace(s_errorTrace, zfsFQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            appendText(text, mile);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        }
        case 4:
            appendFrenchNumber(text, 0, distanceOf(parameters), 1);
            appendText(text, yards);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        case 6:
            appendFrenchNumber(text, 0, (short)distanceOf(parameters), 1);
            appendText(text, mile);
            return appendText(text, kind == 2 ? un : kind == 3 ? une : emptyText);
        }
        unknownValue(text, zfsF, name, unitOf(parameters));
        return 0;
    case 234: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, direcTion);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 233: {
        const char *words = emptyText;
        if (hasPhrase(phrasesOf(parameters), 0))
            words = aussitot;
        if (hasPhrase(phrasesOf(parameters), 1))
            words = aussitotEncore;
        return appendText(text, words);
    }
    case 232: {
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        appendFrenchHours(text, hour);
        appendText(text, minute != 0 ? heures : heuresp);
        if (minute == 1)
            return appendText(text, unep);
        if (minute != 0)
            return appendFrenchNumber(text, text->m_isFinal, minute, 2);
        return appendText(text, emptyText);
    }
    case 231:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, est);
        case 2:
            return appendText(text, nord);
        case 3:
            return appendText(text, ouest);
        case 4:
            return appendText(text, sud);
        }
        break;
    case 230: {
        const char *words = tournez;
        if (hasPhrase(phrasesOf(parameters), 2))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 4;
        return appendText(text, words);
    }
    case 229: {
        const char *words = prenez;
        if (hasPhrase(phrasesOf(parameters), 3))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 8;
        return appendText(text, words);
    }
    case 227:
        return appendText(text, emptyText);
    case 225:
        return appendFrenchNumber(text, text->m_isFinal, roadNumber(roadOf(parameters)), 0);
    case 228:
        if (countOf(parameters) <= 0)
            return appendText(text, navigaTionp);
        appendText(text, navigaTion);
        return appendFrenchNumber(text, text->m_isFinal, countOf(parameters), 0);
    }
    rgTrace(s_errorTrace, zfsFDTokenDNichtBehandelt, 1710, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
