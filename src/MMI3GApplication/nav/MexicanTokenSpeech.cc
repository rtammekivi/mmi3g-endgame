/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char *const s_distancePrepositions[] __asm__("d_0947affc");

extern const char emptyText[] __asm__("s_09479e7c");
extern const char pvz[] __asm__("s_0947a9b4");
extern const char una2[] __asm__("s_0947aa64");
extern const char pnz[] __asm__("s_0947aa6c");
extern const char zfsE[] __asm__("s_0947aae4");
extern const char zfsEDParamNull[] __asm__("s_0947ab24");
extern const char zfsParamNull[] __asm__("s_0947ab40");
extern const char la[] __asm__("s_0947ab54");
extern const char esCalap[] __asm__("s_0947ab58");
extern const char esCala[] __asm__("s_0947ab64");
extern const char el[] __asm__("s_0947ab70");
extern const char desTinop[] __asm__("s_0947ab74");
extern const char desTino[] __asm__("s_0947ab80");
extern const char tDestino[] __asm__("s_0947ab8c");
extern const char aLaZonaDe[] __asm__("s_0947ab98");
extern const char aLa[] __asm__("s_0947aba8");
extern const char al[] __asm__("s_0947abb0");
extern const char tZonaDestino[] __asm__("s_0947abb4");
extern const char autoPista[] __asm__("s_0947abc4");
extern const char caretera[] __asm__("s_0947abd0");
extern const char interEuropea[] __asm__("s_0947abdc");
extern const char autoVia[] __asm__("s_0947abec");
extern const char comarcal[] __asm__("s_0947abf8");
extern const char nacional[] __asm__("s_0947ac04");
extern const char elTrazado[] __asm__("s_0947ac10");
extern const char enDiagonal[] __asm__("s_0947ac1c");
extern const char cerrado[] __asm__("s_0947ac28");
extern const char medio[] __asm__("s_0947ac30");
extern const char enLa[] __asm__("s_0947ac38");
extern const char calle[] __asm__("s_0947ac40");
extern const char tMcc[] __asm__("s_0947ac48");
extern const char tNditrb[] __asm__("s_0947ac50");
extern const char tNditr[] __asm__("s_0947ac5c");
extern const char tDitrb[] __asm__("s_0947ac64");
extern const char tDitr[] __asm__("s_0947ac6c");
extern const char tPorLaDib[] __asm__("s_0947ac74");
extern const char por[] __asm__("s_0947ac84");
extern const char tALaDib[] __asm__("s_0947ac88");
extern const char tDeLaDi[] __asm__("s_0947ac94");
extern const char de[] __asm__("s_0947aca0");
extern const char tPorLaDi[] __asm__("s_0947aca4");
extern const char tALaDi[] __asm__("s_0947acb0");
extern const char a[] __asm__("s_0947acbc");
extern const char dereChap[] __asm__("s_0947acc0");
extern const char dereCha[] __asm__("s_0947accc");
extern const char izquierDap[] __asm__("s_0947acd8");
extern const char izquierDa[] __asm__("s_0947ace8");
extern const char hoRasp[] __asm__("s_0947acf8");
extern const char hoRa[] __asm__("s_0947ad04");
extern const char tTrb[] __asm__("s_0947ad0c");
extern const char tTr[] __asm__("s_0947ad14");
extern const char todoRecto[] __asm__("s_0947ad1c");
extern const char proxima[] __asm__("s_0947ad28");
extern const char tDuranteDistKm[] __asm__("s_0947ad30");
extern const char tDuranteDist[] __asm__("s_0947ad44");
extern const char tAtencionADist[] __asm__("s_0947ad54");
extern const char atencion[] __asm__("s_0947ad68");
extern const char tADist[] __asm__("s_0947ad78");
extern const char metroS[] __asm__("s_0947ad84");
extern const char un[] __asm__("s_0947ad90");
extern const char kiloMetro[] __asm__("s_0947ad9c");
extern const char kiloMetroS[] __asm__("s_0947ada8");
extern const char pies[] __asm__("s_0947adb8");
extern const char unCuarToDe[] __asm__("s_0947adc0");
extern const char unaMedia[] __asm__("s_0947add0");
extern const char unoSTresCuarToSDe[] __asm__("s_0947addc");
extern const char zfsEQuarterLuNichtBehandelt[] __asm__("s_0947adf8");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_0947ae1c");
extern const char milia[] __asm__("s_0947ae3c");
extern const char yardas[] __asm__("s_0947ae44");
extern const char una[] __asm__("s_0947ae4c");
extern const char miliaS[] __asm__("s_0947ae58");
extern const char deNuevo[] __asm__("s_0947ae64");
extern const char ho[] __asm__("s_0947ae70");
extern const char raS[] __asm__("s_0947ae74");
extern const char yy[] __asm__("s_0947ae7c");
extern const char minutoS[] __asm__("s_0947ae80");
extern const char este[] __asm__("s_0947ae8c");
extern const char norte[] __asm__("s_0947ae94");
extern const char oeste[] __asm__("s_0947ae9c");
extern const char sur[] __asm__("s_0947aea4");
extern const char navegacionp[] __asm__("s_0947aea8");
extern const char navegacion[] __asm__("s_0947aeb4");
extern const char zfsEDTokenDNichtBehandelt[] __asm__("s_0947aec0");
extern const char zfsTokenNichtBehandelt[] __asm__("s_0947aee8");

int appendMexicanNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine) __asm__("FUN_082e545c");
int appendMexicanOrdinal(CSpeechText *text, int value, int isFeminine) __asm__("FUN_082e574c");

int appendMexicanToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082e58a8");

int appendMexicanToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    const char *article = 0;
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsEDParamNull, 825);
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
            appendText(text, la);
            return appendText(text, text->m_isFinal ? esCalap : esCala);
        case 1:
        case 3:
            appendText(text, el);
            return appendText(text, text->m_isFinal ? desTinop : desTino);
        }
        unknownValue(text, zfsE, tDestino, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 4:
            appendText(text, aLaZonaDe);
            return appendText(text, text->m_isFinal ? esCalap : esCala);
        case 2:
            appendText(text, aLa);
            return appendText(text, text->m_isFinal ? esCalap : esCala);
        case 3:
            appendText(text, aLaZonaDe);
            return appendText(text, text->m_isFinal ? desTinop : desTino);
        case 1:
            appendText(text, al);
            return appendText(text, text->m_isFinal ? desTinop : desTino);
        }
        unknownValue(text, zfsE, tZonaDestino, targetKindOf(parameters));
        return 0;
    case 249:
        article = emptyText;
        kind = 3;
        goto road;
    case 250:
        article = la;
        kind = 2;
        goto road;
    case 251:
        kind = 1;
    case 252:
    road:
        road = roadOf(parameters);
        if (isMotorway(road->m_class)) {
            if (article)
                appendText(text, article);
            return appendText(text, autoPista);
        }
        if (isInternationalRoad(road->m_class)) {
            if (article)
                appendText(text, article);
            appendText(text, caretera);
            return appendText(text, interEuropea);
        }
        if (isExpressway(road->m_class)) {
            if (article)
                appendText(text, article);
            appendText(text, caretera);
            return appendText(text, autoVia);
        }
        if (isFederalRoad(road->m_class)) {
            if (article)
                appendText(text, article);
            appendText(text, caretera);
            return appendText(text, comarcal);
        }
        if (isNationalRoad(road->m_class)) {
            if (article)
                appendText(text, article);
            appendText(text, caretera);
            return appendText(text, nacional);
        }
        if (!kind) {
            unknownRoad();
            return 0;
        }
        if (kind > 1)
            return appendText(text, elTrazado);
        if (article)
            appendText(text, article);
        return appendText(text, caretera);
    case 248: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, pnz);
        appendMexicanNumber(text, !suffix && text->m_isFinal, roadNumber(roadOf(parameters)), 1, 0);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 247:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, enDiagonal);
        case 2:
            return appendText(text, cerrado);
        case 3:
            return appendText(text, medio);
        case 4:
            appendText(text, enLa);
            appendMexicanOrdinal(text, laneOf(parameters), 1);
            return appendText(text, calle);
        }
        unknownValue(text, zfsE, tMcc, turnSharpness(parameters));
        return 0;
    case 236:
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        name = tNditrb;
        goto finalSide;
    case 237:
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        name = tNditr;
        goto side;
    case 240:
        name = tDitrb;
    finalSide:
        if (turnSide(parameters) != 3)
            goto towards;
        goto straight;
    case 241:
        name = tDitr;
    side:
        if (turnSide(parameters) != 3)
            goto towards;
        goto straight;
    case 242:
        name = tPorLaDib;
        article = por;
        goto turn;
    case 245:
        name = tALaDib;
        goto towards;
    case 244:
        name = tDeLaDi;
        article = de;
        goto turn;
    case 243:
        name = tPorLaDi;
        article = por;
        goto turn;
    case 246:
        name = tALaDi;
    towards:
        article = a;
    turn:
        switch (turnSide(parameters)) {
        case 1:
            appendText(text, article);
            appendText(text, la);
            return appendText(text, text->m_isFinal ? dereChap : dereCha);
        case 2:
            appendText(text, article);
            appendText(text, la);
            return appendText(text, text->m_isFinal ? izquierDap : izquierDa);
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
            appendMexicanNumber(text, text->m_isFinal, turnSide(parameters) - 4, 0, 1);
            return appendText(text, hoRasp);
        case 5:
            appendMexicanNumber(text, text->m_isFinal, turnSide(parameters) - 4, 0, 1);
            return appendText(text, hoRa);
        }
        unknownValue(text, zfsE, name, turnSide(parameters));
        return 0;
    case 238:
        name = tTrb;
        goto straight;
    case 239:
        name = tTr;
    straight:
        if (turnSide(parameters) == 3)
            return appendText(text, todoRecto);
        unknownValue(text, zfsE, name, turnSide(parameters));
        return 0;
    case 234:
        if (countOf(parameters) <= 1)
            return appendText(text, proxima);
    case 235:
        return appendMexicanOrdinal(text, countOf(parameters), 1);
    case 230:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        name = tDuranteDistKm;
        kind = 1;
        goto distance;
    case 232:
        name = tDuranteDist;
        kind = 1;
        goto distance;
    case 229:
        if (!distanceOf(parameters))
            return appendText(text, atencion);
        name = tAtencionADist;
        goto distance;
    case 233:
        name = tADist;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsE, name, distanceOf(parameters));
            return 0;
        }
        appendText(text, s_distancePrepositions[kind]);
        switch (unitOf(parameters)) {
        case 1:
            appendMexicanNumber(text, 0, distanceOf(parameters), 0, 0);
            return appendText(text, metroS);
        case 2:
            if (distanceOf(parameters) == 1) {
                appendText(text, un);
                return appendText(text, kiloMetro);
            }
            appendMexicanNumber(text, 0, distanceOf(parameters), 0, 0);
            appendText(text, kiloMetroS);
            return appendText(text, text->m_isFinal ? emptyText : pvz);
        case 3:
            appendMexicanNumber(text, 0, distanceOf(parameters), 0, 0);
            return appendText(text, pies);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, unCuarToDe);
                break;
            case 2:
                appendText(text, unaMedia);
                break;
            case 3:
                appendText(text, unoSTresCuarToSDe);
                break;
            default:
                rgTrace(s_errorTrace, zfsEQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, milia);
        }
        case 4:
            appendMexicanNumber(text, 0, distanceOf(parameters), 0, 1);
            return appendText(text, yardas);
        case 6:
            if (distanceOf(parameters) == 1) {
                appendText(text, una);
                return appendText(text, milia);
            }
            appendMexicanNumber(text, 0, distanceOf(parameters), 0, 1);
            return appendText(text, miliaS);
        }
        unknownValue(text, zfsE, name, unitOf(parameters));
        return 0;
    case 228:
        if (parameters->m_direction.m_text)
            break;
        return appendText(text, emptyText);
    case 227: {
        article = emptyText;
        if (hasPhrase(phrasesOf(parameters), 0))
            article = deNuevo;
        return appendText(text, article);
    }
    case 226: {
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (hour == 1) {
            appendText(text, una2);
            if (minute != 0)
                appendText(text, hoRa);
        } else {
            appendMexicanNumber(text, 0, hour, 0, 1);
            appendText(text, ho);
            appendText(text, raS);
        }
        if (minute != 0) {
            if (minute <= 9)
                appendText(text, yy);
            else
                appendText(text, yy);
            appendMexicanNumber(text, text->m_isFinal, minute, 0, 0);
            return appendText(text, minutoS);
        }
        return appendText(text, emptyText);
    }
    case 220:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, este);
        case 2:
            return appendText(text, norte);
        case 3:
            return appendText(text, oeste);
        case 4:
            return appendText(text, sur);
        }
        break;
    case 218:
        return appendMexicanNumber(text, text->m_isFinal, roadNumber(roadOf(parameters)), 1, 0);
    case 219:
        if (countOf(parameters) <= 0)
            return appendText(text, navegacionp);
        appendText(text, navegacion);
        return appendMexicanNumber(text, text->m_isFinal, countOf(parameters), 1, 0);
    case 221:
    case 222:
    case 223:
    case 224:
    case 225:
        return appendText(text, emptyText);
    }
    rgTrace(s_errorTrace, zfsEDTokenDNichtBehandelt, 1374, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
