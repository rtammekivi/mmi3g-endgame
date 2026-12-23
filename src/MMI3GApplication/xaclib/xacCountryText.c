/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
typedef struct {
    int m_language;
    int m_length;
    char m_characters[256][2];
} SXacText;

enum { CountryText, CountryName, CountryShortName };

extern const char s_german[] __asm__("s_099299f0");
extern char g_countryText[256] __asm__("d_09a5c2cc");
extern char g_countryName[] __asm__("d_09a5c3cc");

int xacFindCountry(int *country, const char *name) __asm__("FUN_082863f8");
int xacSetCountry(int *country, int value) __asm__("FUN_08285d32");
int xacFindCountryText(const int *language, const int *country, int *id) __asm__("FUN_08286234");
int xacGetTextById(const int *id, SXacText *text) __asm__("FUN_0828266c");
int xacToString(const SXacText *text, char *string, int size) __asm__("FUN_08282ad4");
int xacGetCountryName(const int *country, char *name) __asm__("FUN_0828604c");
int xacGetCountryShortName(const int *country, char *name) __asm__("FUN_0828613c");
const char *xacCountryText(int number, int kind) __asm__("FUN_08f48fbc");

const char *xacCountryText(int number, int kind)
{
    SXacText text;
    int language;
    int country;
    int id;
    if (xacFindCountry(&language, s_german))
        return 0;
    if (xacSetCountry(&country, number))
        return 0;
    if (kind == CountryText) {
        if (xacFindCountryText(&country, &language, &id))
            return 0;
        if (xacGetTextById(&id, &text))
            return 0;
        if (xacToString(&text, g_countryText, sizeof g_countryText))
            return 0;
        return g_countryText;
    } else if (kind == CountryName) {
        if (xacGetCountryName(&country, g_countryName))
            return 0;
        return g_countryName;
    } else if (kind == CountryShortName) {
        if (xacGetCountryShortName(&country, g_countryName))
            return 0;
        return g_countryName;
    }
    return 0;
}
