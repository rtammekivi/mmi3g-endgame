/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CNameResultC1Ev=0x08301d88 _ZN11CNameSearchC1Ev=0x08ccdc4c _ZN9CSecTimerC1Ev=0x082f2954 strchr=0x0804ce00 strcmp=0x0804bcd4 strcpy=0x08048cd0 strlen=0x0804cc08 strncmp=0x0804b0cc */
#include "CSecDriver.h"
#include "CStreetNameSearch.h"

extern const char loaderNotReady[] __asm__("s_09484e50");
extern const char loaderState[] __asm__("s_09484e8c");
extern const char noArticles[] __asm__("s_09484ec8");
extern const char hasArticles[] __asm__("s_09484f1c");
extern const char usesUtf8[] __asm__("s_09484f70");
extern const char nullName[] __asm__("s_09484f98");
extern const char noDatabases[] __asm__("s_09484fcc");
extern const char searchCity[] __asm__("s_09485010");
extern const char searchStreet[] __asm__("s_09485040");
extern const char defaultCountry[] __asm__("s_09485070");
extern const char searchCountry[] __asm__("s_0948507c");
extern const char invalidResult[] __asm__("s_094850ac");
extern const char emptyPhoneme[] __asm__("s_094850e4");
extern const char nameAccepted[] __asm__("s_09485120");
extern const char nameRejected[] __asm__("s_09485174");
extern const char bracesAccepted[] __asm__("s_094851cc");
extern const char bracesRejected[] __asm__("s_09485218");
extern const char nameDiffers[] __asm__("s_09485268");
extern const char escapedQuote[] __asm__("s_094852c0");
extern const char wordBreak[] __asm__("s_094852c4");
extern const char phonemeWithGender[] __asm__("s_094852c8");
extern const char phonemeFound[] __asm__("s_09485304");
extern const char listFailed[] __asm__("s_09485338");
extern const char noCountryLanguage[] __asm__("s_09485370");
extern const char searchFailed[] __asm__("s_094853c8");
extern const unsigned char characterTypes[] __asm__("d_098758f5");

extern "C" unsigned textLength(const char *text) __asm__("strlen");
extern "C" char *findCharacter(const char *text, int character) __asm__("strchr");
extern "C" char *strcpy(char *target, const char *source);
int currentNameLanguage() __asm__("FUN_08edb240");

enum { LOADER_TIME = 3000 };

void CSecDriver::initializeStreetNames()
{
    CSecTimer timer;
    CNameLoader *loader = CNameLoader::instance();
    timer.start();
    while (!timer.isExpired(LOADER_TIME) && loader->state() != 2)
        hbSleep(20);
    if (timer.isExpired(LOADER_TIME))
        secWarning.print(loaderNotReady, LOADER_TIME);
    nameDatabase = loader->database();
    secInfo.print(loaderState, loader->state(), nameDatabase);
    if (nameDatabase) {
        nameDatabase->attach();
        CNameLookup *lookup = nameLookup(nameDatabase);
        if (!(lookup->features(0) & 128)) {
            secWarning.print(noArticles);
            m_settings.m_328 = 0;
        } else {
            secInfo.print(hasArticles);
            m_settings.m_328 = 1;
        }
        m_settings.m_332 = 0;
        if (!(lookup->encoding(0) & 0x10000000)) {
            secInfo.print(usesUtf8);
            m_settings.m_332 = 1;
        }
    }
}

int CSecDriver::retrieveNamePhoneme(CSecText &phoneme, const char *name, int isCity, int country, char *gender)
{
    const char *text;
    const char *at = 0;
    int isStart = 1;
    char code[2] = { 0, 0 };
    if (gender)
        *gender = 0;
    if (!name) {
        secWarning.print(nullName);
        return 0;
    }
    if (m_settings.m_368 && retrievePhoneme(name, phoneme))
        return 1;
    if (!nameDatabase) {
        initializeStreetNames();
        if (!nameDatabase) {
            secWarning.print(noDatabases);
            return 0;
        }
    }
    CNameSearch search;
    unsigned short countryId = country;
    if (isCity) {
        strcpy(search.m_city, name);
        search.m_kind = 3;
        if (m_isTraced)
            secInfo.print(searchCity, search.m_city);
    } else {
        strcpy(search.m_street, name);
        search.m_kind = 24;
        if (m_isTraced)
            secInfo.print(searchStreet, search.m_street);
    }
    CNameLookup *lookup = nameLookup(nameDatabase);
    const char *countryName = lookup->countryName(countryId, (short)currentNameLanguage(), 0);
    if (countryName)
        strcpy(search.m_country, countryName);
    else
        strcpy(search.m_country, defaultCountry);
    if (m_isTraced)
        secInfo.print(searchCountry, search.m_country);
    if (lookup && lookup->search(search, 1)) {
        CNameResult result;
        if (lookup->result(0, 0, 0, &result, 0, 1)) {
            lookup->finish();
            int isComplete = 0;
            const char *found = result.m_name;
            text = result.m_phoneme;
            at = text;
            int isMissing = !text;
            if (isMissing) {
                secWarning.print(invalidResult);
                return 0;
            }
            if (isMissing <= 0 && !textLength(text)) {
                secWarning.print(emptyPhoneme);
                return 0;
            }
            if (textLength(found) == textLength(name) + 4) {
                if (found[textLength(name)] == ',' && found[textLength(name) + 1] == ' ') {
                    secInfo.print(nameAccepted, found, name);
                } else {
                    secInfo.print(nameRejected, found, name);
                    return 0;
                }
            } else if (findCharacter(found, '(')) {
                if ((int)textLength(name) == findCharacter(found, '(') - found) {
                    secInfo.print(bracesAccepted, name, found);
                } else {
                    secInfo.print(bracesRejected, found, name);
                    return 0;
                }
            } else if (strcmp(name, found)) {
                secInfo.print(nameDiffers, found, name);
                return 0;
            }
            phoneme.clear();
            char character;
            while ((character = *at) && !isComplete) {
                if (isStart) {
                    if (characterTypes[(unsigned char)character] & 3) {
                        code[0] = character;
                        at++;
                        code[1] = *at++;
                        while (characterTypes[(unsigned char)*at] & 3)
                            at++;
                    }
                    if (characterTypes[(unsigned char)*at] & 4) {
                        if (gender)
                            *gender = *at - '0';
                        at++;
                        if (characterTypes[(unsigned char)*at] & 4) {
                            if (gender) {
                                *gender *= 10;
                                *gender += *at - '0';
                            }
                            at++;
                        }
                    }
                    isStart = 0;
                }
                switch (*at) {
                case '"':
                    phoneme.append(escapedQuote);
                    break;
                case '\'':
                    if (at != text) {
                        if (*(at - 1) != '\\')
                            phoneme.append(escapedQuote);
                    } else {
                        phoneme.append('\'');
                    }
                    break;
                case ' ':
                    phoneme.append(wordBreak);
                    break;
                case (char)0xb5:
                    if (code[0]) {
                        const char *language = languageName(country);
                        if (!language) {
                            secWarning.print(noCountryLanguage, country);
                            return 0;
                        }
                        if (strncmp(code, language, 2))
                            break;
                    }
                    isComplete = 1;
                    break;
                default:
                    phoneme.append(*at);
                    break;
                }
                at++;
            }
            phoneme.finish();
            if (gender)
                secInfo.print(phonemeWithGender, *gender, text, phoneme.text());
            else
                secInfo.print(phonemeFound, text, phoneme.text());
            return 1;
        }
        secWarning.print(listFailed);
        return 0;
    }
    secWarning.print(searchFailed, name);
    return 0;
}
