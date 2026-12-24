/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc strcmp=0x0804bcd4 stricmp=0x0804a764 */

typedef struct SXacAreaInfo SXacAreaInfo;
struct SXacAreaInfo {
    int m_country;
    short m_area;
    int m_index;
    int m_12[2];
};

extern short countryAmount __asm__("d_09a5fa60");
extern int currentCountry __asm__("d_09a5fa64");
extern SXacAreaInfo countries[] __asm__("d_09d95778");

enum { LANGUAGES = 88 };

void *memset(void *target, int value, unsigned size);
int strcmp(const char *first, const char *second);
int stricmp(const char *first, const char *second);
int xacGetAreaInfo(int index, SXacAreaInfo *info) __asm__("FUN_0827ddcc");
const char *xacGetTextString(int text, int language) __asm__("FUN_08281d90");
int xacGetIteratorCountry(const int *iterator, int *country) __asm__("FUN_08285d0e");
int xacIsCountryValid(const int *iterator, int *valid) __asm__("FUN_08285dbc");
int xacFirstCountry(int *iterator) __asm__("FUN_08286330");
int xacNextCountry(int *iterator) __asm__("FUN_08286384");

int getCurrentArea(void) __asm__("FUN_09390b28");
int getCurrentIndex(void) __asm__("FUN_09390b4c");
void readCountries(void) __asm__("FUN_09390b74");
int selectCountryCode(int country) __asm__("FUN_09390c04");
int findCountryLanguage(const char *name) __asm__("FUN_09390c50");
int findCountry(const char *name) __asm__("FUN_09390cb8");
int selectCountry(const char *name, int language) __asm__("FUN_09390d78");

int getCurrentArea(void)
{
    return countries[currentCountry].m_area;
}

int getCurrentIndex(void)
{
    return countries[currentCountry].m_index;
}

void readCountries(void)
{
    int error = 0;
    countryAmount = 0;
    while (!error && countryAmount < 100) {
        error = xacGetAreaInfo(countryAmount, &countries[countryAmount]);
        if (error || !countries[countryAmount].m_country)
            break;
        countryAmount++;
    }
    SXacAreaInfo *last = &countries[countryAmount];
    memset(last, 0, sizeof(SXacAreaInfo));
}

int selectCountryCode(int country)
{
    for (SXacAreaInfo *info = countries; info->m_country; info++) {
        if (info->m_country == country)
            return currentCountry = info - countries;
    }
    return -1;
}

int findCountryLanguage(const char *name)
{
    int country = countries[currentCountry].m_country;
    for (int i = 1; i <= LANGUAGES; i++) {
        const char *text = xacGetTextString(country, i);
        if (text && !stricmp(name, text))
            return i;
    }
    return 0;
}

int findCountry(const char *name)
{
    int iterator;
    int isValid;
    int language;
    int found = -1;
    xacFirstCountry(&iterator);
    xacIsCountryValid(&iterator, &isValid);
    if (isValid) {
        do {
            xacGetIteratorCountry(&iterator, &language);
            for (unsigned char i = 0; i < countryAmount; i++) {
                if (!strcmp(name, xacGetTextString(countries[i].m_country, language))) {
                    found = i;
                    break;
                }
            }
            xacNextCountry(&iterator);
            xacIsCountryValid(&iterator, &isValid);
            if (!isValid)
                break;
        } while (found == -1);
    }
    return found;
}

int selectCountry(const char *name, int language)
{
    int found = -1;
    if (language >= 1 && language <= LANGUAGES) {
        for (SXacAreaInfo *info = countries; info->m_country; info++) {
            const char *text = xacGetTextString(info->m_country, language);
            if (text && !stricmp(name, text))
                found = currentCountry = info - countries;
        }
    } else {
        found = findCountry(name);
        if (found != -1)
            currentCountry = found;
    }
    return found;
}
