/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char emptyText[] __asm__("s_09472d58");
extern const char pnz[] __asm__("s_09473d40");
extern const char zfsI[] __asm__("s_09473dbc");
extern const char zfsIDParamNull[] __asm__("s_09473dd8");
extern const char zfsParamNull[] __asm__("s_09473df4");
extern const char vostra[] __asm__("s_09473e08");
extern const char metaIntermedia[] __asm__("s_09473e10");
extern const char metap[] __asm__("s_09473e20");
extern const char meta[] __asm__("s_09473e28");
extern const char tMeta[] __asm__("s_09473e30");
extern const char zonaDellaVostra[] __asm__("s_09473e38");
extern const char tMetaZona[] __asm__("s_09473e4c");
extern const char su[] __asm__("s_09473e58");
extern const char lAuto[] __asm__("s_09473e5c");
extern const char la[] __asm__("s_09473e64");
extern const char sulla[] __asm__("s_09473e68");
extern const char strada[] __asm__("s_09473e70");
extern const char europea[] __asm__("s_09473e78");
extern const char nazionale[] __asm__("s_09473e80");
extern const char statale[] __asm__("s_09473e8c");
extern const char stradap[] __asm__("s_09473e94");
extern const char leggermente[] __asm__("s_09473e9c");
extern const char stretto[] __asm__("s_09473ea8");
extern const char centro[] __asm__("s_09473eb0");
extern const char nella[] __asm__("s_09473eb8");
extern const char tMcs[] __asm__("s_09473ec0");
extern const char tDsb[] __asm__("s_09473ec8");
extern const char tDs[] __asm__("s_09473ed0");
extern const char aDesTrap[] __asm__("s_09473ed8");
extern const char aDesTra[] __asm__("s_09473ee8");
extern const char aSinisTrap[] __asm__("s_09473ef4");
extern const char aSinisTra[] __asm__("s_09473f04");
extern const char ore[] __asm__("s_09473f14");
extern const char unaOra[] __asm__("s_09473f18");
extern const char tNdsdb[] __asm__("s_09473f24");
extern const char tDsdb[] __asm__("s_09473f2c");
extern const char tNdsd[] __asm__("s_09473f34");
extern const char tDsd[] __asm__("s_09473f3c");
extern const char dritto[] __asm__("s_09473f44");
extern const char prossima[] __asm__("s_09473f4c");
extern const char tAttenzioneTraDistUn[] __asm__("s_09473f58");
extern const char attenzioneTraDistUna[] __asm__("s_09473f74");
extern const char tAttenzioneTraDist[] __asm__("s_09473f8c");
extern const char attenzione[] __asm__("s_09473fa4");
extern const char tPerDist[] __asm__("s_09473fb0");
extern const char tPerDistKm[] __asm__("s_09473fbc");
extern const char tTraDistKm[] __asm__("s_09473fcc");
extern const char tTraDist[] __asm__("s_09473fdc");
extern const char per[] __asm__("s_09473fe8");
extern const char tra[] __asm__("s_09473fec");
extern const char metri[] __asm__("s_09473ff0");
extern const char unChiloMetro[] __asm__("s_09473ff8");
extern const char chiloMetri[] __asm__("s_09474014");
extern const char piedi[] __asm__("s_09474024");
extern const char unQuarToDi[] __asm__("s_0947402c");
extern const char mezzo[] __asm__("s_09474040");
extern const char treQuarTiDi[] __asm__("s_09474048");
extern const char zfsIQuarterLuNichtBehandelt[] __asm__("s_09474060");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09474084");
extern const char miglio[] __asm__("s_094740a4");
extern const char iarde[] __asm__("s_094740ac");
extern const char unMiglio[] __asm__("s_094740b4");
extern const char miglia[] __asm__("s_094740c8");
extern const char un[] __asm__("s_094740d0");
extern const char una[] __asm__("s_094740d4");
extern const char inDireZione[] __asm__("s_094740d8");
extern const char argumentText[] __asm__("s_094740ec");
extern const char e[] __asm__("s_094740f0");
extern const char unap[] __asm__("s_094740f4");
extern const char rota[] __asm__("s_094740fc");
extern const char toriap[] __asm__("s_09474104");
extern const char toria[] __asm__("s_0947410c");
extern const char est[] __asm__("s_09474114");
extern const char nord[] __asm__("s_09474118");
extern const char ovest[] __asm__("s_09474120");
extern const char sud[] __asm__("s_09474128");
extern const char voltare[] __asm__("s_0947412c");
extern const char seguire[] __asm__("s_09474134");
extern const char andare[] __asm__("s_0947413c");
extern const char prendere[] __asm__("s_09474144");
extern const char uscitap[] __asm__("s_09474150");
extern const char uscita[] __asm__("s_09474158");
extern const char navigaZionep[] __asm__("s_09474160");
extern const char navigaZione[] __asm__("s_09474170");
extern const char zfsIDTokenDNichtBehandelt[] __asm__("s_09474180");
extern const char zfsTokenNichtBehandelt[] __asm__("s_094741a8");

int appendItalianNumber(CSpeechText *text, int isFinal, int value) __asm__("FUN_082dd4f4");
int appendItalianCardinal(CSpeechText *text, int isFinal, int value) __asm__("FUN_082dd6d4");
int appendItalianOrdinal(CSpeechText *text, int value) __asm__("FUN_082dd724");

int appendItalianToken(CSpeechText *text, int token, SSpeechParameters *parameters) __asm__("FUN_082dd830");

int appendItalianToken(CSpeechText *text, int token, SSpeechParameters *parameters)
{
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsIDParamNull, 1109);
        speechError(3, zfsParamNull);
        return 0;
    }
    switch (token) {
    case 255:
        return appendText(text, emptyText);
    case 254:
        switch (targetKindOf(parameters)) {
        yours:
            appendText(text, vostra);
            if (!kind)
                goto goal;
        case 2:
        case 4:
            return appendText(text, metaIntermedia);
        case 1:
        case 3:
        goal:
            return appendText(text, text->m_isFinal ? metap : meta);
        }
        unknownValue(text, zfsI, tMeta, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 1:
            goto yours;
        case 3:
        case 4:
            appendText(text, zonaDellaVostra);
            goto goal;
        case 2:
            kind = 1;
            goto yours;
        }
        unknownValue(text, zfsI, tMetaZona, targetKindOf(parameters));
        return 0;
    case 250:
        kind = 1;
    case 251:
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            if (!kind)
                appendText(text, su);
            appendText(text, lAuto);
            goto street;
        }
        if (isInternationalRoad(road->m_class)) {
            appendText(text, kind ? la : sulla);
            appendText(text, strada);
            return appendText(text, europea);
        }
        if (isNationalRoad(road->m_class)) {
            appendText(text, kind ? la : sulla);
            appendText(text, strada);
            return appendText(text, nazionale);
        }
        if (road->m_class == 38) {
            appendText(text, kind ? la : sulla);
            appendText(text, strada);
            return appendText(text, statale);
        }
        if (!kind) {
            unknownRoad();
            return 0;
        }
        appendText(text, la);
    case 252:
    street:
        return appendText(text, text->m_isFinal ? stradap : strada);
    case 249: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, pnz);
        int isFinal = !suffix && text->m_isFinal;
        appendItalianCardinal(text, isFinal, roadNumber(roadOf(parameters)));
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 248:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, leggermente);
        case 2:
            return appendText(text, stretto);
        case 3:
            return appendText(text, centro);
        case 4:
            appendText(text, nella);
            appendItalianOrdinal(text, laneOf(parameters));
            return appendText(text, strada);
        }
        unknownValue(text, zfsI, tMcs, turnSharpness(parameters));
        return 0;
    case 245:
        name = tDsb;
        goto turn;
    case 246:
        name = tDs;
    turn:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, text->m_isFinal ? aDesTrap : aDesTra);
        case 2:
            return appendText(text, text->m_isFinal ? aSinisTrap : aSinisTra);
        case 4:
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
            appendItalianCardinal(text, text->m_isFinal, turnSide(parameters) - 4);
            return appendText(text, ore);
        case 5:
            return appendText(text, unaOra);
        }
        unknownValue(text, zfsI, name, turnSide(parameters));
        return 0;
    case 241:
        name = tNdsdb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 242:
        name = tDsdb;
        goto direction;
    case 243:
        name = tNdsd;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 244:
        name = tDsd;
    direction:
        switch (turnSide(parameters)) {
        case 1:
        case 2:
            goto turn;
        case 3:
            return appendText(text, dritto);
        }
        unknownValue(text, zfsI, name, turnSide(parameters));
        return 0;
    case 239:
        if (countOf(parameters) <= 1)
            return appendText(text, prossima);
    case 240:
        return appendItalianOrdinal(text, countOf(parameters));
    case 233:
        name = tAttenzioneTraDistUn;
        kind = 2;
        goto attention;
    case 222:
        name = attenzioneTraDistUna;
        kind = 3;
        goto attention;
    case 234:
        name = tAttenzioneTraDist;
        kind = 0;
    attention:
        if (!distanceOf(parameters))
            return appendText(text, attenzione);
        goto distance;
    case 235:
        name = tPerDist;
        kind = 1;
        goto distance;
    case 236:
        name = tPerDistKm;
        kind = 1;
        goto wholeDistance;
    case 237:
        name = tTraDistKm;
    wholeDistance:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 238:
        name = tTraDist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsI, name, distanceOf(parameters));
            return 0;
        }
        appendText(text, kind == 1 ? per : tra);
        switch (unitOf(parameters)) {
        case 1:
            appendItalianCardinal(text, 0, distanceOf(parameters));
            appendText(text, metri);
            break;
        case 2:
            if (distanceOf(parameters) == 1) {
                appendText(text, unChiloMetro);
                break;
            }
            appendItalianCardinal(text, 0, distanceOf(parameters));
            appendText(text, chiloMetri);
            break;
        case 3:
            appendItalianCardinal(text, 0, distanceOf(parameters));
            return appendText(text, piedi);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, unQuarToDi);
                break;
            case 2:
                appendText(text, mezzo);
                break;
            case 3:
                appendText(text, treQuarTiDi);
                break;
            default:
                rgTrace(s_errorTrace, zfsIQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, miglio);
        }
        case 4:
            appendItalianCardinal(text, 0, distanceOf(parameters));
            appendText(text, iarde);
            break;
        case 6:
            if (distanceOf(parameters) == 1) {
                appendText(text, unMiglio);
                break;
            }
            appendItalianCardinal(text, 0, distanceOf(parameters));
            appendText(text, miglia);
            break;
        default:
            goto unknownUnit;
        }
        return appendText(text, kind == 2 ? un : kind == 3 ? una : emptyText);
    unknownUnit:
        unknownValue(text, zfsI, name, unitOf(parameters));
        return 0;
    case 232: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, inDireZione);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 231: {
        short hour;
        short minute;
        short second;
        char number[4];
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (minute != 0) {
            if (hour == 1)
                appendText(text, una);
            else
                appendItalianCardinal(text, 0, hour);
            appendText(text, e);
            return appendItalianNumber(text, text->m_isFinal, minute);
        }
        if (hour == 1)
            return appendText(text, unap);
        return appendItalianCardinal(text, text->m_isFinal, hour);
    }
    case 230:
        appendText(text, rota);
        return appendText(text, text->m_isFinal ? toriap : toria);
    case 229:
        return appendText(text, emptyText);
    case 228:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, est);
        case 2:
            return appendText(text, nord);
        case 3:
            return appendText(text, ovest);
        case 4:
            return appendText(text, sud);
        }
        break;
    case 227: {
        const char *words = voltare;
        if (hasPhrase(phrasesOf(parameters), 0))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 1;
        return appendText(text, words);
    }
    case 226: {
        const char *words = seguire;
        if (hasPhrase(phrasesOf(parameters), 1))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 2;
        return appendText(text, words);
    }
    case 225: {
        const char *words = andare;
        if (hasPhrase(phrasesOf(parameters), 2))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 4;
        return appendText(text, words);
    }
    case 224: {
        const char *words = prendere;
        if (hasPhrase(phrasesOf(parameters), 3))
            words = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 8;
        return appendText(text, words);
    }
    case 223:
        return appendText(text, text->m_isFinal ? uscitap : uscita);
    case 221:
        return appendItalianCardinal(text, text->m_isFinal, roadNumber(roadOf(parameters)));
    case 247:
        if (countOf(parameters) <= 0)
            return appendText(text, navigaZionep);
        appendText(text, navigaZione);
        return appendItalianCardinal(text, text->m_isFinal, countOf(parameters));
    }
    rgTrace(s_errorTrace, zfsIDTokenDNichtBehandelt, 1728, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
