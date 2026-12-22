/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

extern const char *const s_distancePrepositions[] __asm__("d_09471940");

extern const char emptyText[] __asm__("s_09470310");
extern const char ee[] __asm__("s_094712ac");
extern const char pvz[] __asm__("s_09471354");
extern const char pnz[] __asm__("s_09471358");
extern const char zfsPor[] __asm__("s_094713d4");
extern const char zfsPorDParamNull[] __asm__("s_09471404");
extern const char zfsParamNull[] __asm__("s_09471420");
extern const char oDesTinoIntercalar[] __asm__("s_09471434");
extern const char oDesTinop[] __asm__("s_09471450");
extern const char oDesTino[] __asm__("s_09471460");
extern const char tODestino[] __asm__("s_09471470");
extern const char localDe[] __asm__("s_0947147c");
extern const char desTinoIntercalar[] __asm__("s_09471488");
extern const char desTinop[] __asm__("s_094714a0");
extern const char desTino[] __asm__("s_094714ac");
extern const char tLocalDestino[] __asm__("s_094714b8");
extern const char autoestraDap[] __asm__("s_094714c8");
extern const char autoestraDa[] __asm__("s_094714d8");
extern const char autoestraDaIntereuropeia[] __asm__("s_094714e8");
extern const char viaRapida[] __asm__("s_09471508");
extern const char estradaNacional[] __asm__("s_09471514");
extern const char estradap[] __asm__("s_09471528");
extern const char estrada[] __asm__("s_09471534");
extern const char emAnguloObliquo[] __asm__("s_0947153c");
extern const char emAnguloRecto[] __asm__("s_09471550");
extern const char meio[] __asm__("s_09471560");
extern const char na[] __asm__("s_09471568");
extern const char rua[] __asm__("s_0947156c");
extern const char tMor[] __asm__("s_09471570");
extern const char tNdiEmfrenteb[] __asm__("s_09471578");
extern const char tNdiEmfrente[] __asm__("s_09471588");
extern const char tDiEmfrenteb[] __asm__("s_09471598");
extern const char pela[] __asm__("s_094715a8");
extern const char tDiEmfrente[] __asm__("s_094715b0");
extern const char tADib[] __asm__("s_094715c0");
extern const char tPelaDi[] __asm__("s_094715c8");
extern const char tPelaDib[] __asm__("s_094715d4");
extern const char tADi[] __asm__("s_094715e0");
extern const char a[] __asm__("s_094715e8");
extern const char direitap[] __asm__("s_094715ec");
extern const char direita[] __asm__("s_094715f8");
extern const char esquerdap[] __asm__("s_09471600");
extern const char esquerda[] __asm__("s_0947160c");
extern const char tEmfrenteb[] __asm__("s_09471618");
extern const char tEmfrente[] __asm__("s_09471624");
extern const char emFrente[] __asm__("s_09471630");
extern const char proxima[] __asm__("s_0947163c");
extern const char tDistKm[] __asm__("s_09471644");
extern const char tAposDist[] __asm__("s_09471650");
extern const char tAtencaoAposDist[] __asm__("s_0947165c");
extern const char atencao[] __asm__("s_09471670");
extern const char tADist[] __asm__("s_09471684");
extern const char metros[] __asm__("s_09471690");
extern const char um[] __asm__("s_0947169c");
extern const char quiloMetro[] __asm__("s_094716a8");
extern const char quiloMetros[] __asm__("s_094716bc");
extern const char pes[] __asm__("s_094716cc");
extern const char umQuartoDe[] __asm__("s_094716d4");
extern const char meia[] __asm__("s_094716e4");
extern const char tresQuartoSDe[] __asm__("s_094716ec");
extern const char zfsPorQuarterLuNichtBehandelt[] __asm__("s_09471700");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_09471728");
extern const char milha[] __asm__("s_09471748");
extern const char jardaS[] __asm__("s_09471754");
extern const char uma[] __asm__("s_09471764");
extern const char milhaS[] __asm__("s_09471770");
extern const char direccao[] __asm__("s_09471780");
extern const char argumentText[] __asm__("s_0947178c");
extern const char umaHoRa[] __asm__("s_09471790");
extern const char umaHoRap[] __asm__("s_0947179c");
extern const char hoRas[] __asm__("s_094717ac");
extern const char hoRasp[] __asm__("s_094717b8");
extern const char leste[] __asm__("s_094717c4");
extern const char norte[] __asm__("s_094717cc");
extern const char oeste[] __asm__("s_094717d4");
extern const char sul[] __asm__("s_094717dc");
extern const char navegacaop[] __asm__("s_094717e0");
extern const char navegacao[] __asm__("s_094717ec");
extern const char zfsPorDTokenDNichtBehandelt[] __asm__("s_094717f8");
extern const char zfsTokenNichtBehandelt[] __asm__("s_09471820");

int appendPortugueseCardinal(CSpeechText *text, int isFinal, int value, int isMasculine) __asm__("FUN_082da7e4");
int appendPortugueseOrdinal(CSpeechText *text, int value, int isFeminine) __asm__("FUN_082da83c");
void appendPortugueseNumber(CSpeechText *text, int isFinal, int value, int isMasculine) __asm__("FUN_082da4e8");

int appendPortugueseToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082da96c");

int appendPortugueseToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    const char *preposition = 0;
    const char *name = 0;
    int kind = 0;
    const SSpeechRoad *road;
    if (!parameters) {
        rgTrace(s_errorTrace, zfsPorDParamNull, 954);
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
            return appendText(text, oDesTinoIntercalar);
        case 1:
        case 3:
            return appendText(text, text->m_isFinal ? oDesTinop : oDesTino);
        }
        unknownValue(text, zfsPor, tODestino, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 4:
            appendText(text, localDe);
        case 2:
            return appendText(text, desTinoIntercalar);
        case 3:
            appendText(text, localDe);
        case 1:
            return appendText(text, text->m_isFinal ? desTinop : desTino);
        }
        unknownValue(text, zfsPor, tLocalDestino, targetKindOf(parameters));
        return 0;
    case 227:
        return appendText(text, emptyText);
    case 251:
        kind = 1;
    case 252:
        road = roadOf(parameters);
        if (isMotorway(road->m_class))
            return appendText(text, text->m_isFinal ? autoestraDap : autoestraDa);
        if (isInternationalRoad(road->m_class))
            return appendText(text, autoestraDaIntereuropeia);
        if (isExpressway(road->m_class))
            return appendText(text, viaRapida);
        isFederalRoad(road->m_class);
        if (isNationalRoad(road->m_class))
            return appendText(text, estradaNacional);
        if (!kind) {
            unknownRoad();
            return 0;
        }
        return appendText(text, text->m_isFinal ? estradap : estrada);
    case 250: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, pnz);
        int isFinal = !suffix && text->m_isFinal;
        appendPortugueseCardinal(text, isFinal, roadNumber(roadOf(parameters)), 1);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 249:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, emAnguloObliquo);
        case 2:
            return appendText(text, emAnguloRecto);
        case 3:
            return appendText(text, meio);
        case 4:
            appendText(text, na);
            appendPortugueseOrdinal(text, laneOf(parameters), 1);
            return appendText(text, text->m_isFinal ? emptyText : rua);
        }
        unknownValue(text, zfsPor, tMor, turnSharpness(parameters));
        return 0;
    case 239:
        name = tNdiEmfrenteb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto finalSide;
    case 240:
        name = tNdiEmfrente;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto side;
    case 243:
        name = tDiEmfrenteb;
    finalSide:
        if (turnSide(parameters) != 3)
            goto choose;
        goto straight;
    case 229:
        preposition = pela;
        goto side;
    case 228:
        preposition = pela;
        goto finalSide;
    case 244:
        name = tDiEmfrente;
    side:
        if (turnSide(parameters) != 3)
            goto choose;
        goto straight;
    case 247:
        name = tADib;
        goto towards;
    case 246:
        name = tPelaDi;
        preposition = pela;
        goto turn;
    case 245:
        name = tPelaDib;
        preposition = pela;
        goto turn;
    case 248:
        name = tADi;
        goto towards;
    choose:
        if (!preposition)
    towards:
            preposition = a;
    turn:
        switch (turnSide(parameters)) {
        case 1:
            appendText(text, preposition);
            return appendText(text, text->m_isFinal ? direitap : direita);
        case 2:
            appendText(text, preposition);
            return appendText(text, text->m_isFinal ? esquerdap : esquerda);
        }
        unknownValue(text, zfsPor, name, turnSide(parameters));
        return 0;
    case 241:
        name = tEmfrenteb;
        goto straight;
    case 242:
        name = tEmfrente;
    straight:
        if (turnSide(parameters) == 3)
            return appendText(text, emFrente);
        unknownValue(text, zfsPor, name, turnSide(parameters));
        return 0;
    case 237:
        if (countOf(parameters) <= 1)
            return appendText(text, proxima);
    case 238:
        return appendPortugueseOrdinal(text, countOf(parameters), 1);
    case 234:
        name = tDistKm;
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 235:
        name = tAposDist;
        kind = 2;
        goto distance;
    case 233:
        name = tAtencaoAposDist;
        kind = 2;
        if (!distanceOf(parameters))
            return appendText(text, atencao);
        goto distance;
    case 236:
        name = tADist;
        kind = 1;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsPor, name, distanceOf(parameters));
            return 0;
        }
        if (kind)
            appendText(text, s_distancePrepositions[kind]);
        switch (unitOf(parameters)) {
        case 1:
            appendPortugueseCardinal(text, 0, distanceOf(parameters), 1);
            return appendText(text, metros);
        case 2:
            if (distanceOf(parameters) == 1) {
                appendText(text, um);
                return appendText(text, quiloMetro);
            }
            appendPortugueseCardinal(text, 0, distanceOf(parameters), 1);
            appendText(text, quiloMetros);
            return appendText(text, text->m_isFinal ? emptyText : pvz);
        case 3:
            appendPortugueseCardinal(text, 0, distanceOf(parameters), 1);
            return appendText(text, pes);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, umQuartoDe);
                break;
            case 2:
                appendText(text, meia);
                break;
            case 3:
                appendText(text, tresQuartoSDe);
                break;
            default:
                rgTrace(s_errorTrace, zfsPorQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, milha);
        }
        case 4:
            appendPortugueseCardinal(text, 0, distanceOf(parameters), 0);
            return appendText(text, jardaS);
        case 6:
            if (distanceOf(parameters) == 1) {
                appendText(text, uma);
                return appendText(text, milha);
            }
            appendPortugueseCardinal(text, 0, distanceOf(parameters), 0);
            return appendText(text, milhaS);
        }
        unknownValue(text, zfsPor, name, unitOf(parameters));
        return 0;
    case 232: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, direccao);
        appendText(text, direction->m_text);
        return appendText(text, argumentText);
    }
    case 231: {
        char number[4];
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (hour == 1) {
            if (minute != 0)
                appendText(text, umaHoRa);
            else
                appendText(text, umaHoRap);
        } else {
            appendPortugueseCardinal(text, 0, hour, 0);
            appendText(text, minute != 0 ? hoRas : hoRasp);
        }
        if (minute != 0) {
            appendText(text, ee);
            appendPortugueseNumber(text, text->m_isFinal, minute, 1);
            return appendText(text, text->m_isFinal ? emptyText : pnz);
        }
        return appendText(text, emptyText);
    }
    case 230:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, leste);
        case 2:
            return appendText(text, norte);
        case 3:
            return appendText(text, oeste);
        case 4:
            return appendText(text, sul);
        }
        break;
    case 226:
        if (countOf(parameters) <= 0)
            return appendText(text, navegacaop);
        appendText(text, navegacao);
        return appendPortugueseCardinal(text, text->m_isFinal, countOf(parameters), 1);
    }
    rgTrace(s_errorTrace, zfsPorDTokenDNichtBehandelt, 1496, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
