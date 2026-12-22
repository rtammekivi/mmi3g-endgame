/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CFDDestinationNowC1Ev=0x082fcd3c _ZN27CFDRoadAttributesAdditionalC1Ev=0x082fbe00 _ZN27CFDUseRoadfeatureAdditionalC1Ev=0x082fe154 _ZN28CFDDestinationTypeAdditionalC1Ev=0x082feb14 _ZN29CFDPrepSpecialPointAdditionalC1Ev=0x082fb8fc _ZN30CFDDestinationStreetAdditionalC1Ev=0x082fa450 _ZN31CFDOntoNumberedStreetAdditionalC1Ev=0x0830057c _ZN36CFDFollowingNumberedStreetAdditionalC1Ev=0x082fbb18 _ZN42CFDFollowingOnwardNumberedStreetAdditionalC1Ev=0x082fdcf4 _ZN8CSecTextC1Ev=0x08e7cad4 strlen=0x0804cc08 */
#include "CSecDriver.h"
#include "CSpeechPhrase.h"

extern const char noNotTunnel[] __asm__("s_0948594c");
extern const char noBridge[] __asm__("s_09485988");
extern const char noNotBridge[] __asm__("s_094859c0");
extern const char noFillingStation[] __asm__("s_094859fc");
extern const char streetNotSpoken[] __asm__("s_09485a38");
extern const char destinationNotSpoken[] __asm__("s_09485a74");
extern const char languageEnd[] __asm__("s_09485aa4");

extern "C" unsigned textLength(const char *text) __asm__("strlen");
void textToMultibyte(const char *text, CSecText &converted) __asm__("FUN_08304264");

CSpeechPhrase *CSecDriver::followingAddition(const CSpeechAnnouncement *announcement)
{
    CSecText converted;
    CSecText phoneme;
    CSecText result;
    if (!announcement)
        return new (additionMemory) CFDDestinationNow;
    int country = announcement->country();
    const char *language = languageName(country);
    CSpeechPhrase *phrase = 0;
    switch (announcement->status(0)) {
    case SSYS_NUMSTR_WEITER_FOLGEN:
        phrase = new (additionMemory) CFDFollowingOnwardNumberedStreetAdditional;
        break;
    case SSYS_NUMSTR_INRI_FOLGEN:
        phrase = new (additionMemory) CFDFollowingNumberedStreetAdditional;
        break;
    case SSYS_AUFDIE_NUMSTR:
    case SSYS_AUFDIE_STRTYP:
        phrase = new (additionMemory) CFDOntoNumberedStreetAdditional;
        break;
    case SSYS_NUMSTR_INRI_WEITER_FOLGEN:
        phrase = new (additionMemory) CFDFollowingOnwardNumberedStreetAdditional;
        break;
    case SSYS_TOPIC_AUTOZUG:
        phrase = new (additionMemory) CFDUseRoadfeatureAdditional;
        phrase->setRoadFeature(14);
        break;
    case SSYS_TOPIC_FAEHRE:
        phrase = new (additionMemory) CFDUseRoadfeatureAdditional;
        phrase->setRoadFeature(13);
        break;
    case SSYS_TOPIC_TUNNEL:
        phrase = new (additionMemory) CFDPrepSpecialPointAdditional;
        phrase->setRoadFeature(4);
        break;
    case SSYS_TOPIC_NOT_TUNNEL:
        secInfo.print(noNotTunnel);
        break;
    case SSYS_TOPIC_BRUECKE:
        secInfo.print(noBridge);
        break;
    case SSYS_TOPIC_NOT_BRUECKE:
        secInfo.print(noNotBridge);
        break;
    case SSYS_TOPIC_TANKSTELLE:
        secInfo.print(noFillingStation);
        break;
    case SSYS_TOPIC_PARKHAUS:
        phrase = new (additionMemory) CFDPrepSpecialPointAdditional;
        phrase->setRoadFeature(3);
        break;
    case SSYS_TOPIC_RASTPLATZ:
        phrase = new (additionMemory) CFDPrepSpecialPointAdditional;
        phrase->setRoadFeature(1);
        break;
    case SSYS_TOPIC_PARKPLATZ:
        phrase = new (additionMemory) CFDPrepSpecialPointAdditional;
        phrase->setRoadFeature(2);
        break;
    case SSYS_TOPIC_NEBENSPUR:
        phrase = new (additionMemory) CFDPrepSpecialPointAdditional;
        phrase->setRoadFeature(0);
        break;
    case SSYS_TOPIC_MAUT:
        phrase = new (additionMemory) CFDRoadAttributesAdditional;
        phrase->setRoadFeature(11);
        break;
    case SSYS_ZIELANHANG_INDIEZIELSTRASSE: {
        CSecText street;
        char kind = 0;
        int isNamed = 0;
        if (m_settings.m_option336 && !m_settings.m_option352 && announcement->street())
            isNamed = 1;
        phrase = new (additionMemory) CFDDestinationStreetAdditional;
        if (isNamed && streetName(announcement->street(), street, &kind))
            phrase->setStreetName(secTextContent(&street));
        else if (!street.isEmpty())
            secInfo.print(streetNotSpoken, secTextContent(&street));
        break;
    }
    case SSYS_ZIELANHANG_PARKPLATZ:
        phrase = new (additionMemory) CFDDestinationTypeAdditional;
        phrase->setDestinationType(0);
        break;
    case SSYS_ZIELANHANG_PARKHAUS:
        phrase = new (additionMemory) CFDDestinationTypeAdditional;
        phrase->setDestinationType(1);
        break;
    case SSYS_ZIELANHANG_RASTPLATZ:
        phrase = new (additionMemory) CFDDestinationTypeAdditional;
        phrase->setDestinationType(2);
        break;
    default:
        return 0;
    }
    if (!phrase)
        return new (additionMemory) CFDDestinationNow;
    phrase->setRoadType(phraseFromRoad(announcement->road(0)));
    if (announcement->status(0) == SSYS_AUFDIE_STRTYP || announcement->status(0) == SSYS_ZIELANHANG_INDIEZIELSTRASSE)
        return phrase;
    if (announcement->streetNumber() > 0) {
        phrase->setStreetNumber(announcement->streetNumber());
        phrase->setNumberPrefix(spelled(announcement->numberPrefix()));
        phrase->setNumberSuffix(spelled(announcement->numberSuffix()));
    }
    phrase->setCompass(compassCode(announcement->compass()));
    if (m_settings.m_option352) {
        secInfo.print(destinationNotSpoken);
        return phrase;
    }
    const char *text = announcement->text();
    if (!text || !textLength(text))
        return phrase;
    textToMultibyte(announcement->text(), converted);
    if (retrieveNamePhoneme(phoneme, announcement->text(), 1, country, 0)) {
        result.print(m_settings.m_phonemeStart);
        if (language) {
            result.print('(');
            result.print(language);
            result.print(languageEnd);
        }
        result.print(secTextContent(&phoneme));
        result.print(m_settings.m_phonemeMode);
        result.print(secTextContent(&converted));
        result.print(m_settings.m_phonemeEnd);
        phrase->setPlaceName(secTextContent(&result));
    } else if (!m_settings.m_option340) {
        phrase->setPlaceName(secTextContent(&converted));
    }
    if (retrieveNamePhoneme(phoneme, announcement->text(), 0, country, 0)) {
        result.print(m_settings.m_phonemeStart);
        if (language) {
            result.print('(');
            result.print(language);
            result.print(languageEnd);
        }
        result.print(secTextContent(&phoneme));
        result.print(m_settings.m_phonemeMode);
        result.print(secTextContent(&converted));
        result.print(m_settings.m_phonemeEnd);
        phrase->setStreetName(secTextContent(&result));
    } else if (!m_settings.m_option340) {
        phrase->setStreetName(secTextContent(&converted));
    }
    return phrase;
}
