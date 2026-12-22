/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navNumberSpeech.h"
#include "navSpeechTokens.h"

extern const char emptyText[] __asm__("s_0946acd0");
extern const char wenden[] __asm__("s_0946afd4");
extern const char zfsD[] __asm__("s_0946be00");
extern const char zfsDDParamNull[] __asm__("s_0946be84");
extern const char zfsParamNull[] __asm__("s_0946bea0");
extern const char ziel[] __asm__("s_0946beb4");
extern const char zwischenziel[] __asm__("s_0946bebc");
extern const char tZiel[] __asm__("s_0946becc");
extern const char zielgebiet[] __asm__("s_0946bed4");
extern const char tZielgeb[] __asm__("s_0946bee0");
extern const char autobahn[] __asm__("s_0946beec");
extern const char europastrasse[] __asm__("s_0946bef8");
extern const char schnellstrasse[] __asm__("s_0946bf08");
extern const char bundesstrasse[] __asm__("s_0946bf18");
extern const char nationalstrasse[] __asm__("s_0946bf28");
extern const char strasse[] __asm__("s_0946bf38");
extern const char halb[] __asm__("s_0946bf40");
extern const char scharf[] __asm__("s_0946bf48");
extern const char mitte[] __asm__("s_0946bf50");
extern const char inDie[] __asm__("s_0946bf58");
extern const char von[] __asm__("s_0946bf60");
extern const char tHms[] __asm__("s_0946bf64");
extern const char tRlb[] __asm__("s_0946bf6c");
extern const char tRl[] __asm__("s_0946bf74");
extern const char rechts[] __asm__("s_0946bf7c");
extern const char links[] __asm__("s_0946bf84");
extern const char tNrlgb[] __asm__("s_0946bf8c");
extern const char tRlgb[] __asm__("s_0946bf94");
extern const char tNrlg[] __asm__("s_0946bf9c");
extern const char tRlg[] __asm__("s_0946bfa4");
extern const char geradeaus[] __asm__("s_0946bfac");
extern const char ein[] __asm__("s_0946bfb8");
extern const char naechste[] __asm__("s_0946bfbc");
extern const char naechsten[] __asm__("s_0946bfc8");
extern const char scharfRechts[] __asm__("s_0946bfd4");
extern const char halbRechts[] __asm__("s_0946bfe4");
extern const char halbLinks[] __asm__("s_0946bff0");
extern const char scharfLinks[] __asm__("s_0946bffc");
extern const char tEntfEinen[] __asm__("s_0946c00c");
extern const char tNachEntfKm[] __asm__("s_0946c01c");
extern const char tAchtungNachEntf[] __asm__("s_0946c02c");
extern const char achtung[] __asm__("s_0946c040");
extern const char tNachEntf[] __asm__("s_0946c048");
extern const char nach[] __asm__("s_0946c054");
extern const char meter[] __asm__("s_0946c05c");
extern const char metern[] __asm__("s_0946c064");
extern const char kilometer[] __asm__("s_0946c06c");
extern const char kilometern[] __asm__("s_0946c078");
extern const char fuss[] __asm__("s_0946c084");
extern const char einerViertel[] __asm__("s_0946c08c");
extern const char einerHalben[] __asm__("s_0946c09c");
extern const char einerDreiViertel[] __asm__("s_0946c0ac");
extern const char zfsDQuarterLuNichtBehandelt[] __asm__("s_0946c0c0");
extern const char zfsQuarterNichtBehandelt[] __asm__("s_0946c0e4");
extern const char meile[] __asm__("s_0946c104");
extern const char yards[] __asm__("s_0946c10c");
extern const char meilen[] __asm__("s_0946c114");
extern const char inRichtung[] __asm__("s_0946c11c");
extern const char uhr[] __asm__("s_0946c128");
extern const char ost[] __asm__("s_0946c12c");
extern const char nord[] __asm__("s_0946c130");
extern const char west[] __asm__("s_0946c138");
extern const char sued[] __asm__("s_0946c140");
extern const char jetzt[] __asm__("s_0946c148");
extern const char zfsDDTokenDNichtBehandelt[] __asm__("s_0946c150");
extern const char zfsTokenNichtBehandelt[] __asm__("s_0946c178");

int appendGermanNumber(CSpeechText *text, int isFinal, int value, int form) __asm__("FUN_082d4130");
int appendGermanOrdinal(CSpeechText *text, int value) __asm__("FUN_082d43b8");
int appendGermanInflectedOrdinal(CSpeechText *text, int value) __asm__("FUN_082d4404");

int appendGermanToken(CSpeechText *text, int token, const SSpeechParameters *parameters) __asm__("FUN_082d451c");

int appendGermanToken(CSpeechText *text, int token, const SSpeechParameters *parameters)
{
    int isAccusative = 0;
    const char *name;
    const SSpeechRoad *road;
    char number[4];
    if (!parameters) {
        rgTrace(s_errorTrace, zfsDDParamNull, 1212);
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
            return appendText(text, ziel);
        case 2:
        case 4:
            return appendText(text, zwischenziel);
        }
        unknownValue(text, zfsD, tZiel, targetKindOf(parameters));
        return 0;
    case 253:
        switch (targetKindOf(parameters)) {
        case 1:
            return appendText(text, ziel);
        case 2:
            return appendText(text, zwischenziel);
        case 3:
        case 4:
            return appendText(text, zielgebiet);
        }
        unknownValue(text, zfsD, tZielgeb, targetKindOf(parameters));
        return 0;
    case 251:
        isAccusative = 1;
    case 252: {
        road = roadOf(parameters);
        if (isMotorway(road->m_class))
            return appendText(text, autobahn);
        if (isInternationalRoad(road->m_class))
            return appendText(text, europastrasse);
        if (isExpressway(road->m_class))
            return appendText(text, schnellstrasse);
        if (isFederalRoad(road->m_class))
            return appendText(text, bundesstrasse);
        if (isNationalRoad(road->m_class))
            return appendText(text, nationalstrasse);
        if (!isAccusative) {
            unknownRoad();
            return 0;
        }
        return appendText(text, strasse);
    }
    case 250: {
        road = roadOf(parameters);
        const char *suffix = roadSuffixOf(road, 2);
        appendRoadPrefix(text, parameters, 0);
        int isFinal = 0;
        if (!suffix && text->m_isFinal)
            isFinal = 1;
        appendGermanNumber(text, isFinal, roadNumber(road), 0);
        appendRoadSuffix(text, suffix);
        return appendText(text, emptyText);
    }
    case 249:
        switch (turnSharpness(parameters)) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, halb);
        case 2:
            return appendText(text, scharf);
        case 3:
            return appendText(text, mitte);
        case 4:
            appendText(text, inDie);
            appendGermanOrdinal(text, laneOf(parameters));
            return appendText(text, von);
        }
        unknownValue(text, zfsD, tHms, turnSharpness(parameters));
        return 0;
    case 247:
        name = tRlb;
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
        unknownValue(text, zfsD, name, turnSide(parameters));
        return 0;
    case 243:
        name = tNrlgb;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 244:
        name = tRlgb;
        goto direction;
    case 245:
        name = tNrlg;
        if (!turnSide(parameters))
            return appendText(text, emptyText);
        goto direction;
    case 246:
        name = tRlg;
    direction:
        switch (turnSide(parameters)) {
        case 1:
            return appendText(text, rechts);
        case 2:
            return appendText(text, links);
        case 3:
            return appendText(text, geradeaus);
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
            return appendGermanNumber(text, text->m_isFinal, turnSide(parameters) - 4, 0);
        case 5:
            return appendText(text, ein);
        }
        unknownValue(text, zfsD, name, turnSide(parameters));
        return 0;
    case 241:
        if (countOf(parameters) <= 1)
            return appendText(text, naechste);
    case 242:
        return appendGermanOrdinal(text, countOf(parameters));
    case 239:
        if (countOf(parameters) <= 1)
            return appendText(text, naechsten);
        goto inflected;
    case 229:
        return appendText(text, emptyText);
    case 228: {
        if (parameters->m_direction.m_angle >= 0) {
            int angle = parameters->m_direction.m_angle;
            if (parameters->m_direction.m_isMirrored)
                angle = 100 - angle;
            if (angle <= 18)
                return appendText(text, scharfRechts);
            if (angle <= 31)
                return appendText(text, rechts);
            if (angle <= 43)
                return appendText(text, halbRechts);
            if (angle <= 56)
                return appendText(text, geradeaus);
            if (angle <= 68)
                return appendText(text, halbLinks);
            if (angle <= 81)
                return appendText(text, links);
            if (angle <= 93)
                return appendText(text, scharfLinks);
            return appendText(text, wenden);
        }
        return appendText(text, emptyText);
    }
    case 240:
    inflected:
        return appendGermanInflectedOrdinal(text, countOf(parameters));
    case 238:
        name = tEntfEinen;
        isAccusative = 1;
        goto wholeDistance;
    case 236:
        name = tNachEntfKm;
    wholeDistance:
        if (!isWholeDistance(parameters))
            return appendText(text, emptyText);
        goto distance;
    case 235:
        name = tAchtungNachEntf;
        if (!distanceOf(parameters))
            return appendText(text, achtung);
        goto distance;
    case 237:
        name = tNachEntf;
    distance:
        if (!distanceOf(parameters))
            return appendText(text, emptyText);
        if (distanceOf(parameters) > 999) {
            unknownValue(text, zfsD, name, distanceOf(parameters));
            return 0;
        }
        if (!isAccusative)
            appendText(text, nach);
        switch (unitOf(parameters)) {
        case 1:
            appendGermanNumber(text, 0, distanceOf(parameters), 0);
            return appendText(text, isAccusative ? meter : metern);
        case 2: {
            int form;
            const char *unit;
            switch (distanceOf(parameters)) {
            case 1:
            case 101:
            case 201:
            case 301:
            case 401:
            case 501:
            case 601:
            case 701:
            case 801:
            case 901:
                form = isAccusative ? 1 : 2;
                unit = kilometer;
                break;
            default:
                form = 0;
                unit = isAccusative ? kilometer : kilometern;
            }
            appendGermanNumber(text, 0, distanceOf(parameters), form);
            return appendText(text, unit);
        }
        case 3:
            appendGermanNumber(text, 0, distanceOf(parameters), 0);
            return appendText(text, fuss);
        case 5: {
            unsigned int quarters = distanceOf(parameters);
            switch (quarters) {
            case 1:
                appendText(text, einerViertel);
                break;
            case 2:
                appendText(text, einerHalben);
                break;
            case 3:
                appendText(text, einerDreiViertel);
                break;
            default:
                rgTrace(s_errorTrace, zfsDQuarterLuNichtBehandelt, quarters);
                speechError(2, zfsQuarterNichtBehandelt);
                return 0;
            }
            return appendText(text, meile);
        }
        case 4:
            appendGermanNumber(text, 0, distanceOf(parameters), 0);
            return appendText(text, yards);
        case 6: {
            int form;
            const char *unit;
            switch (distanceOf(parameters)) {
            case 1:
            case 101:
            case 201:
            case 301:
            case 401:
            case 501:
            case 601:
            case 701:
            case 801:
            case 901:
                form = isAccusative ? 4 : 3;
                unit = meile;
                break;
            default:
                form = 0;
                unit = meilen;
            }
            appendGermanNumber(text, 0, distanceOf(parameters), form);
            return appendText(text, unit);
        }
        }
        unknownValue(text, zfsD, name, unitOf(parameters));
        return 0;
    case 234: {
        const SSpeechDirection *direction = &parameters->m_direction;
        if (!direction->m_text)
            return appendText(text, emptyText);
        appendText(text, inRichtung);
        return appendText(text, direction->m_text);
    }
    case 233: {
        short hour;
        short minute;
        short second;
        readTime(text, parameters, &hour, &minute, &second);
        if (hasSpeechError())
            return 0;
        if (second == 0 && hour == 0 && minute == 0)
            hour = 24;
        if (hour == 1)
            appendText(text, ein);
        else
            appendGermanNumber(text, 0, hour, 0);
        if (minute == 0 && text->m_isFinal)
            appendText(text, uhr);
        else
            appendText(text, uhr);
        if (minute != 0)
            return appendGermanNumber(text, text->m_isFinal, minute, 0);
        return appendText(text, emptyText);
    }
    case 232:
        road = roadOf(parameters);
        switch ((road->m_flags >> 16) & 7) {
        case 0:
            return appendText(text, emptyText);
        case 1:
            return appendText(text, ost);
        case 2:
            return appendText(text, nord);
        case 3:
            return appendText(text, west);
        case 4:
            return appendText(text, sued);
        }
        break;
    case 231:
        return appendText(text, jetzt);
    case 230:
        if (countOf(parameters) <= 0)
            return appendText(text, emptyText);
        return appendGermanNumber(text, text->m_isFinal, countOf(parameters), 0);
    }
    rgTrace(s_errorTrace, zfsDDTokenDNichtBehandelt, 1796, token);
    speechError(2, zfsTokenNichtBehandelt);
    return 0;
}
