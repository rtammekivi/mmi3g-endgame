/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "CISLitColumns.h"
#include "CLwtSDSFileHeader.h"
#include "lwtTracing.h"

extern "C" int strcmp(const char *first, const char *second);

struct SLanguageCountry {
    char m_name[8];
    int m_country;
};

struct SCountryCode {
    char m_name[2];
    unsigned char m_language;
};

struct SLanguageCode {
    char m_name[2];
};

enum { LanguageSize = 6, CountryAmount = 126 };

extern const SLanguageCountry languageCountries[] __asm__("d_099223f8");
extern const SLanguageCode languageCodes[] __asm__("d_099224c4");
extern const SCountryCode countryCodes[] __asm__("d_099224f0");
extern const char countryTable[] __asm__("d_099224f0");
extern const char languageTable[] __asm__("d_099224c4");
extern const char badCountry[] __asm__("s_09922278");

int CLwtSDSFileHeader::setLanguage(int country)
{
    int i = 0;
    while (languageCountries[i].m_country && languageCountries[i].m_country != country)
        i++;
    if (languageCountries[i].m_country == country)
        copyLitText(m_language, languageCountries[i].m_name, LanguageSize);
    return 0;
}

int CLwtSDSFileHeader::setLanguage(const CISLitColumns *const columns)
{
    int isKnown = 0;
    short country = columns->m_level;
    if (country >= 1 && country <= CountryAmount) {
        m_language[5] = 0;
        m_language[4] = countryTable[(country - 1) * 3 + 1];
        m_language[3] = countryTable[(country - 1) * 3];
        m_language[2] = '_';
        unsigned char language = countryTable[(country - 1) * 3 + 2];
        m_language[1] = languageTable[(language - 1) * 2 + 1];
        m_language[0] = languageTable[(language - 1) * 2];
        isKnown = 1;
    } else if (columns->m_number > 0) {
        setLanguage(columns->m_number);
    } else {
        lwtTrace(lwtTraceInfo, badCountry, country);
    }
    return isKnown;
}

const char *CLwtSDSFileHeader::getLanguageName(int country)
{
    const char *name = 0;
    for (const SLanguageCountry *entry = languageCountries; !name && entry->m_name[0] && entry->m_country; entry++) {
        if (country == entry->m_country)
            name = entry->m_name;
    }
    return name;
}

int CLwtSDSFileHeader::getCountry() const
{
    int country = 0;
    if (m_language[0]) {
        for (const SLanguageCountry *entry = languageCountries; !country && entry->m_name[0] && entry->m_country; entry++) {
            if (!strcmp(entry->m_name, m_language))
                country = entry->m_country;
        }
    }
    return country;
}
