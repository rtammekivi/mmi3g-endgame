/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char *const s_distancePrepositions[] __asm__("d_094788ec");

extern const char emptyText[] __asm__("s_09477218");
extern const char pvz[] __asm__("s_094781dc");
extern const char una[] __asm__("s_09478288");
extern const char pnz[] __asm__("s_09478290");
extern const char zfsE[] __asm__("s_094782fc");
extern const char zfsEDParamNull[] __asm__("s_0947833c");
extern const char zfsParamNull[] __asm__("s_09478358");
extern const char laEsCalap[] __asm__("s_0947836c");
extern const char laEsCala[] __asm__("s_0947837c");
extern const char elDesTinop[] __asm__("s_0947838c");
extern const char elDesTino[] __asm__("s_0947839c");
extern const char tDestino[] __asm__("s_094783ac");
extern const char aLaZonaDe[] __asm__("s_094783b8");
extern const char esCalap[] __asm__("s_094783c8");
extern const char esCala[] __asm__("s_094783d4");
extern const char aLaEsCalap[] __asm__("s_094783e0");
extern const char aLaEsCala[] __asm__("s_094783f4");
extern const char desTinop[] __asm__("s_09478404");
extern const char desTino[] __asm__("s_09478410");
extern const char alDesTinop[] __asm__("s_0947841c");
extern const char alDesTino[] __asm__("s_0947842c");
extern const char tZonaDestino[] __asm__("s_0947843c");
extern const char esta[] __asm__("s_0947844c");
extern const char la[] __asm__("s_09478454");
extern const char autoPista[] __asm__("s_09478458");
extern const char caretera[] __asm__("s_09478464");
extern const char intereuropea[] __asm__("s_09478470");
extern const char autoVia[] __asm__("s_09478480");
extern const char comarcal[] __asm__("s_0947848c");
extern const char nacional[] __asm__("s_09478498");
extern const char calzada[] __asm__("s_094784a4");
extern const char careterap[] __asm__("s_094784ac");
extern const char enOblicuo[] __asm__("s_094784b8");
extern const char cerrado[] __asm__("s_094784c4");
extern const char delMedio[] __asm__("s_094784cc");
extern const char enLa[] __asm__("s_094784d8");
extern const char calle[] __asm__("s_094784e0");
extern const char tMcc[] __asm__("s_094784e8");
extern const char tNditrb[] __asm__("s_094784f0");
extern const char tNditr[] __asm__("s_094784fc");
extern const char tDitrb[] __asm__("s_09478504");
extern const char tDitr[] __asm__("s_0947850c");
extern const char tPorLaDib[] __asm__("s_09478514");
extern const char por[] __asm__("s_09478524");
extern const char tALaDib[] __asm__("s_09478528");
extern const char tDeLaDi[] __asm__("s_09478534");
extern const char de[] __asm__("s_09478540");
extern const char tPorLaDi[] __asm__("s_09478544");
extern const char tALaDi[] __asm__("s_09478550");
extern const char a[] __asm__("s_0947855c");
extern const char derechap[] __asm__("s_09478560");
extern const char derecha[] __asm__("s_0947856c");
extern const char izquierDap[] __asm__("s_09478574");
extern const char izquierDa[] __asm__("s_09478584");
extern const char hoRasp[] __asm__("s_09478594");
extern const char hoRap[] __asm__("s_094785a0");
extern const char tTrb[] __asm__("s_094785ac");
extern const char tTr[] __asm__("s_094785b4");
extern const char todoRecto[] __asm__("s_094785bc");
extern const char proxima[] __asm__("s_094785c8");
extern const char tDuranteDistKm[] __asm__("s_094785d0");
extern const char tDuranteDist[] __asm__("s_094785e4");
extern const char tAlCaboDeDist[] __asm__("s_094785f4");
extern const char tAtencionADist[] __asm__("s_09478608");
extern const char atencion[] __asm__("s_0947861c");
extern const char tADist[] __asm__("s_09478628");
extern const char metros[] __asm__("s_09478634");
extern const char kiloMetro[] __asm__("s_0947863c");
extern const char kiloMetros[] __asm__("s_0947864c");
extern const char pies[] __asm__("s_0947865c");
extern const char unCuartoDe[] __asm__("s_09478664");
extern const char unaMedia[] __asm__("s_09478674");
extern const char unosTresCuartoSDe[] __asm__("s_09478680");
extern const char zfsEQuarterLuNichtBehandelt[] __asm__("s_09478698");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_094786bc");
extern const char milia[] __asm__("s_094786dc");
extern const char yardas[] __asm__("s_094786e4");
extern const char miliaS[] __asm__("s_094786ec");
extern const char direccion[] __asm__("s_094786f8");
extern const char argumentText[] __asm__("s_09478704");
extern const char deNuevop[] __asm__("s_09478708");
extern const char deNuevo[] __asm__("s_09478714");
extern const char hoRa[] __asm__("s_09478720");
extern const char hoRas[] __asm__("s_09478728");
extern const char yy[] __asm__("s_09478734");
extern const char unMinuto[] __asm__("s_09478738");
extern const char minutoS[] __asm__("s_09478744");
extern const char siga[] __asm__("s_09478750");
extern const char gire[] __asm__("s_09478758");
extern const char conduzca[] __asm__("s_09478760");
extern const char tome[] __asm__("s_0947876c");
extern const char este[] __asm__("s_09478774");
extern const char norte[] __asm__("s_0947877c");
extern const char oeste[] __asm__("s_09478784");
extern const char sur[] __asm__("s_0947878c");
extern const char navegaCionp[] __asm__("s_09478790");
extern const char navegaCion[] __asm__("s_094787a0");
extern const char zfsEDTokenDNichtBehandelt[] __asm__("s_094787b0");
extern const char zfsTokenNichtBehandelt[] __asm__("s_094787d8");

int appendSpanishNumber(CSpeechText *text, int isFinal, int value, int isCounting, int isFeminine) __asm__("FUN_082e23d8");
int appendSpanishOrdinal(CSpeechText *text, int value, int isFeminine) __asm__("FUN_082e26c8");

int appendSpanishToken(CSpeechText *text, int token, SSpeechParameters *parameters) __asm__("FUN_082e2824");

int appendSpanishToken(CSpeechText *text, int token, SSpeechParameters *parameters)
{
    const char *article = 0;
    int kind = 0;
    const char *name;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsEDParamNull, 1194);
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
            return appendText(text, text->m_isFinal ? laEsCalap : laEsCala);
        case 1:
        case 3:
            return appendText(text, text->m_isFinal ? elDesTinop : elDesTino);
        }
        unknownValue(text, zfsE, tDestino, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 4:
            appendText(text, aLaZonaDe);
            return appendText(text, text->m_isFinal ? esCalap : esCala);
        case 2:
            return appendText(text, text->m_isFinal ? aLaEsCalap : aLaEsCala);
        case 3:
            appendText(text, aLaZonaDe);
            return appendText(text, text->m_isFinal ? desTinop : desTino);
        case 1:
            return appendText(text, text->m_isFinal ? alDesTinop : alDesTino);
        }
        unknownValue(text, zfsE, tZonaDestino, targetKindOf(parameters));
        return 0;
    case 249:
        article = esta;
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
            return appendText(text, intereuropea);
        }
        if (isExpressway(road->m_class)) {
            if (article)
                appendText(text, article);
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
        if (article)
            appendText(text, article);
        if (kind > 1)
            return appendText(text, calzada);
        return appendText(text, text->m_isFinal ? careterap : caretera);
    case 248: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, pnz);
        appendSpanishNumber(text, !suffix && text->m_isFinal, roadNumber(roadOf(parameters)), 1, 0);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 247:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, enOblicuo);
        case 2:
            return appendText(text, cerrado);
        case 3:
            return appendText(text, delMedio);
        case 4:
            appendText(text, enLa);
            appendSpanishOrdinal(text, laneOf(parameters), 1);
            return appendText(text, calle);
        }
        unknownValue(text, zfsE, tMcc, turnSharpness(parameters));
        return 0;
    case 236:
        name = tNditrb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto finalSide;
    case 237:
        name = tNditr;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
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
            return appendText(text, text->m_isFinal ? derechap : derecha);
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
            appendSpanishNumber(text, text->m_isFinal, turnSide(parameters) - 4, 0, 1);
            return appendText(text, hoRasp);
        case 5:
            appendSpanishNumber(text, text->m_isFinal, turnSide(parameters) - 4, 0, 1);
            return appendText(text, hoRap);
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
        return appendSpanishOrdinal(text, countOf(parameters), 1);
    case 230:
        name = tDuranteDistKm;
        kind = 1;
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 232:
        name = tDuranteDist;
        kind = 1;
        goto distance;
    case 231:
        name = tAlCaboDeDist;
        kind = 3;
        goto distance;
    case 229:
        name = tAtencionADist;
        if (!distanceOf(parameters))
            return appendText(text, atencion);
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
            appendSpanishNumber(text, 0, distanceOf(parameters), 0, 0);
            return appendText(text, metros);
        case 2:
            appendSpanishNumber(text, 0, distanceOf(parameters), 0, 0);
            if (distanceOf(parameters) == 1)
                return appendText(text, kiloMetro);
            appendText(text, kiloMetros);
            return appendText(text, text->m_isFinal ? emptyText : pvz);
        case 3:
            appendSpanishNumber(text, 0, distanceOf(parameters), 0, 0);
            return appendText(text, pies);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, unCuartoDe);
                break;
            case 2:
                appendText(text, unaMedia);
                break;
            case 3:
                appendText(text, unosTresCuartoSDe);
                break;
            default:
                rgTrace(s_errorTrace, zfsEQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, milia);
        }
        case 4:
            appendSpanishNumber(text, 0, distanceOf(parameters), 0, 1);
            return appendText(text, yardas);
        case 6:
            appendSpanishNumber(text, 0, distanceOf(parameters), 0, 1);
            if (distanceOf(parameters) == 1)
                return appendText(text, milia);
            return appendText(text, miliaS);
        }
        unknownValue(text, zfsE, name, unitOf(parameters));
        return 0;
    case 228: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, direccion);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 227: {
        article = emptyText;
        if (hasPhrase(phrasesOf(parameters), 4))
            article = text->m_isFinal ? deNuevop : deNuevo;
        return appendText(text, article);
    }
    case 226: {
        short hour;
        short minute;
        short second;
        char number[4];
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (hour == 1) {
            appendText(text, una);
            if (text->m_isFinal && minute == 0)
                appendText(text, hoRap);
            else
                appendText(text, hoRa);
        } else {
            appendSpanishNumber(text, 0, hour, 0, 1);
            if (text->m_isFinal && minute == 0)
                appendText(text, hoRasp);
            else
                appendText(text, hoRas);
        }
        if (minute != 0) {
            appendText(text, yy);
            if (minute == 1)
                return appendText(text, unMinuto);
            appendSpanishNumber(text, text->m_isFinal, minute, 0, 0);
            return appendText(text, minutoS);
        }
        return appendText(text, emptyText);
    }
    case 223: {
        article = siga;
        if (hasPhrase(phrasesOf(parameters), 2))
            article = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 4;
        return appendText(text, article);
    }
    case 225: {
        article = gire;
        if (hasPhrase(phrasesOf(parameters), 0))
            article = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 1;
        return appendText(text, article);
    }
    case 224: {
        article = conduzca;
        if (hasPhrase(phrasesOf(parameters), 1))
            article = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 2;
        return appendText(text, article);
    }
    case 222: {
        article = tome;
        if (hasPhrase(phrasesOf(parameters), 3))
            article = emptyText;
        if (parameters)
            parameters->m_usedPhrases |= 8;
        return appendText(text, article);
    }
    case 221:
        return appendText(text, emptyText);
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
        return appendSpanishNumber(text, text->m_isFinal, roadNumber(roadOf(parameters)), 1, 0);
    case 219:
        if (countOf(parameters) <= 0)
            return appendText(text, navegaCionp);
        appendText(text, navegaCion);
        return appendSpanishNumber(text, text->m_isFinal, countOf(parameters), 1, 0);
    }
    rgTrace(s_errorTrace, zfsEDTokenDNichtBehandelt, 1861, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
