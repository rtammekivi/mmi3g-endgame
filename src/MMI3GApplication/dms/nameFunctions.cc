/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct sqlite3_context;
struct Mem;

extern "C" void sqlite3_result_text(sqlite3_context *context, const char *text, int size, void (*destroy)(void *)) __asm__("FUN_0804b510");
extern "C" const char *sqlite3_value_text(Mem *value) __asm__("FUN_0804945c");
extern "C" int compareIgnoreCase(const char *a, const char *b) __asm__("FUN_0804a764");
extern "C" int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");
extern "C" unsigned textLength(const char *text) __asm__("FUN_0804cc08");
extern "C" char *copyText(char *to, const char *from) __asm__("FUN_08048cd0");
extern "C" void *allocateCleared(unsigned count, unsigned size) __asm__("FUN_0804c310");
extern "C" void freeText(void *text) __asm__("FUN_08049654");

enum NameOrder { FIRST_LAST = 1, LAST_COMMA_FIRST = 2, LAST_FIRST = 3 };

typedef const char *(*TextConverter)(const char *text);

class CLanguageConfiguration {
public:
    void getSorting(const CHBString &locale, int *first, int *second, int *third) __asm__("FUN_08890248");
};

CLanguageConfiguration *getLanguageConfiguration() __asm__("FUN_0889021c");

void setNameOrder(const char *locale) __asm__("FUN_085ca660");
void setSortLocale(const char *locale) __asm__("FUN_085ca718");
void resultCopiedText(sqlite3_context *context, const char *text) __asm__("FUN_085ca77c");
char *joinTexts(const char *separator, int count, const char **texts, TextConverter convert) __asm__("FUN_085ca8bc");
char *joinName(const char *first, const char *last, TextConverter convert) __asm__("FUN_085ca994");
const char *keepText(const char *text) __asm__("FUN_085ca8a4");
void displayName(sqlite3_context *context, int count, Mem **values) __asm__("FUN_085caa14");

extern int nameOrder __asm__("d_09ce16bc");
extern int sortThird __asm__("d_09ce16c0");
extern int sortSecond __asm__("d_09ce16c4");
extern int sortFirst __asm__("d_09ce16c8");
extern CHBString sortLocale __asm__("d_09ce16cc");
extern const char *unknownName __asm__("d_09a37c54");
extern const char sEnUs[] __asm__("s_0958a924");
extern const char sEsUs[] __asm__("s_0958a92c");
extern const char sFrCa[] __asm__("s_0958a934");
extern const char sJaJp[] __asm__("s_0958a93c");
extern const char sZhCn[] __asm__("s_0958a944");
extern const char sKoKr[] __asm__("s_0958a94c");
extern const char sEnJp[] __asm__("s_0958a954");
extern const char sEnCn[] __asm__("s_0958a95c");
extern const char sEnKr[] __asm__("s_0958a964");
extern const char sSpace[] __asm__("s_0958a978");
extern const char sComma[] __asm__("s_0958a97c");

void setNameOrder(const char *locale)
{
    if (!compareIgnoreCase(sEnUs, locale) || !compareIgnoreCase(sEsUs, locale) || !compareIgnoreCase(sFrCa, locale))
        nameOrder = LAST_FIRST;
    else if (!compareIgnoreCase(sJaJp, locale) || !compareIgnoreCase(sZhCn, locale) || !compareIgnoreCase(sKoKr, locale)
             || !compareIgnoreCase(sEnJp, locale) || !compareIgnoreCase(sEnCn, locale) || !compareIgnoreCase(sEnKr, locale))
        nameOrder = LAST_FIRST;
    else
        nameOrder = LAST_COMMA_FIRST;
}

void setSortLocale(const char *locale)
{
    if (compareText(sortLocale.c_str(), locale)) {
        sortLocale = locale;
        getLanguageConfiguration()->getSorting(sortLocale, &sortFirst, &sortSecond, &sortThird);
    }
}

void resultCopiedText(sqlite3_context *context, const char *text)
{
    char *copy = 0;
    int length = 0;
    if (text) {
        length = textLength(text);
        copy = (char *)allocateCleared(length + 1, 1);
        if (copy)
            copyText(copy, text);
    }
    sqlite3_result_text(context, copy, length, freeText);
}

char *joinName(const char *first, const char *last, TextConverter convert)
{
    char *name = 0;
    const char *texts[2];
    switch (nameOrder) {
    case FIRST_LAST:
        texts[0] = first;
        texts[1] = last;
        name = joinTexts(sSpace, 2, texts, convert);
        break;
    case LAST_COMMA_FIRST:
        texts[0] = first;
        texts[1] = last;
        name = joinTexts(sComma, 2, texts, convert);
        break;
    case LAST_FIRST:
        texts[0] = last;
        texts[1] = first;
        name = joinTexts(sSpace, 2, texts, convert);
        break;
    }
    return name;
}

void displayName(sqlite3_context *context, int count, Mem **values)
{
    char *name = 0;
    if (count == 2) {
        const char *first = sqlite3_value_text(values[0]);
        const char *last = sqlite3_value_text(values[1]);
        name = joinName(first, last, keepText);
    }
    if (!name) {
        char *copy = (char *)allocateCleared(textLength(unknownName) + 1, 1);
        if (copy) {
            copyText(copy, unknownName);
            name = copy;
        }
    }
    sqlite3_result_text(context, name, name ? textLength(name) : 0, freeText);
}
