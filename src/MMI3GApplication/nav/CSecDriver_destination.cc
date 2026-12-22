/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN32CFDRgRouteIsBeingCalcPlaceStatusC1Ev=0x082fdb1c _ZN32CFDRgRouteIsBeingCalcPlaceStatusD1Ev=0x082f8b80 _ZN8CSecTextC1Ev=0x08e7cad4 strlen=0x0804cc08 */
#include "CSecDriver.h"
#include "CSpeechPhrase.h"

struct CNameSelection {
    int m_0[4];
    int m_city;
    int m_20[7];
};

struct CTargetNumber {
    int m_0[4];
    int m_count;
    int m_20;
    int *m_targets;
    int m_28[13];
};

struct CTargetList {
    int m_0[3];
};

struct CNameLanguages {
    int m_0[2];
};

extern const char noTargetNumber[] __asm__("s_0947f6b8");
extern const char nearestTarget[] __asm__("s_0947f6e8");
extern const char bufferTarget[] __asm__("s_0947f720");
extern const char nameSeparator[] __asm__("s_0947f74c");
extern const char cityStreet[] __asm__("s_0947f750");
extern const char noLongName[] __asm__("s_0947f778");
extern const char noNameId[] __asm__("s_0947f7a4");
extern const char noStreetName[] __asm__("s_0947f7c4");
extern const char noNearestTarget[] __asm__("s_0947f7fc");
extern const char noDestination[] __asm__("s_0947f830");
extern const char noRouteCalculation[] __asm__("s_0947f870");
extern const char destinationCountry[] __asm__("s_0947f8a4");
extern const char languageEnd[] __asm__("s_0947f8d4");
extern const char nameSeparation[] __asm__("s_0947f8d8");
extern const char placeStatus[] __asm__("s_0947f8dc");
extern const char calculationStatus[] __asm__("s_0947f914");

extern "C" unsigned textLength(const char *text) __asm__("strlen");
int initializeTargets(int first, CTargetList *targets, int second, int count) __asm__("FUN_08eabf00");
int currentTargetNumber(int destination, CTargetNumber *number) __asm__("FUN_08ecb728");
int nearestTargetId(int destination, CTargetList *targets) __asm__("FUN_08ecbb20");
int currentNameLanguage() __asm__("FUN_08edb240");
void selectNameLanguages(CNameLanguages *languages, int kind, int language) __asm__("FUN_08edcf18");
int streetNameFromId(const CNameLanguages *languages, char *name, int size, int street, const char *separator, CNameSelection *selection) __asm__("FUN_08edd7e0");
int isNameId(int id) __asm__("FUN_08282790");
int longName(int id, char *name) __asm__("FUN_08279de8");
int nameParent(int id, int level, int language, int isExact) __asm__("FUN_08eda128");
int currentDestination() __asm__("FUN_08ed5fd8");
void textToMultibyte(const char *text, CSecText &converted) __asm__("FUN_08304264");

int CSecDriver::retrieveDestination(int destination, char *city, char *street)
{
    CNameSelection selection;
    CTargetNumber number;
    CTargetList targets;
    CNameLanguages languages;
    int cityId = 0x3ffff;
    int isInvalid = !city | !street;
    if (isInvalid)
        return -1;
    *city = 0;
    *street = 0;
    initializeTargets(0, &targets, 0, 50);
    if (currentTargetNumber(destination, &number)) {
        secInfo.print(noTargetNumber);
        return -1;
    }
    int target = nearestTargetId(destination, &targets);
    secInfo.print(nearestTarget, target);
    if (!target && number.m_count > 0) {
        target = *number.m_targets;
        secInfo.print(bufferTarget, target);
    }
    if (target) {
        selectNameLanguages(&languages, 2, currentNameLanguage());
        if (!streetNameFromId(&languages, street, 224, target & 0xffff7ffe, nameSeparator, &selection)) {
            if (isNameId(selection.m_city))
                cityId = nameParent(selection.m_city, 8, currentNameLanguage(), 1);
            if (isNameId(cityId)) {
                if (!longName(cityId, city)) {
                    secInfo.print(cityStreet, city, street);
                    return 0;
                }
                secInfo.print(noLongName);
                return -1;
            }
            secInfo.print(noNameId);
            return -1;
        }
        secInfo.print(noStreetName);
        return -1;
    }
    secInfo.print(noNearestTarget);
    return -1;
}

void CSecDriver::buildRouteCalculation(const CSpeechAnnouncement *announcement)
{
    CSecText phoneme;
    CSecText result;
    CSecText converted;
    char city[224];
    char street[224];
    *street = 0;
    *city = 0;
    if (retrieveDestination(currentDestination(), city, street))
        secWarning.print(noDestination);
    if (!announcement) {
        secWarning.print(noRouteCalculation);
        return;
    }
    int country = streetCountry(destinationStreet());
    const char *language = languageName(country);
    secInfo.print(destinationCountry, country);
    if (!m_settings.m_option352 && textLength(city) > 1) {
        CSpeechPhrase *phrase = new (phraseMemory) CFDRgRouteIsBeingCalcPlaceStatus;
        textToMultibyte(city, converted);
        if (retrieveNamePhoneme(phoneme, city, 1, country, 0)) {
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
            if (m_settings.m_option336 && textLength(street) > 1) {
                converted.reset();
                textToMultibyte(street, converted);
                if (retrieveNamePhoneme(phoneme, street, 0, country, 0)) {
                    result.print(nameSeparation);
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
                }
            }
        }
        if (!result.isEmpty())
            phrase->setStreetName(secTextContent(&result));
        speechOutput->speak(phrase);
        secInfo.print(placeStatus, secTextContent(&result));
        delete phrase;
    } else {
        CFDRgRouteIsBeingCalcPlaceStatus phrase;
        speechOutput->speak(&phrase);
        secInfo.print(calculationStatus, m_settings.m_option352);
    }
}
