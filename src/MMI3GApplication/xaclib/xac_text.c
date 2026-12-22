/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: strncpy=0x0804b1ac strcpy=0x08048cd0 */

typedef struct {
    int m_language;
    int m_length;
    char m_characters[256][2];
} SXacText;

extern const char s_noCountry[] __asm__("s_0945aef0");

char *strncpy(char *to, const char *from, unsigned size);
char *strcpy(char *to, const char *from);

void xacCopyLanguageCode(char *to, const char *from, int size) __asm__("FUN_08281584");
char *xacFindLanguageCode(void *table, void *key) __asm__("FUN_08281800");
void xacGetLanguageCode(void *table, void *key, char *code) __asm__("FUN_08281864");
char *xacFindCharacter(char *text, int character, int limit) __asm__("FUN_08281eac");
void xacCopyRange(char *to, int size, const char *begin, const char *end) __asm__("FUN_08281f98");
int xacClearText(SXacText *text) __asm__("FUN_08282b30");
void xacCopyCountryCode(char *to, const char *from, int size) __asm__("FUN_08285d70");
char *xacFindCountryCode(void *table, void *key) __asm__("FUN_08285fe8");
void xacGetCountryCode(void *table, void *key, char *code) __asm__("FUN_082860f0");
int xacCopyCharacter(char *to, const char *from) __asm__("FUN_082865ca");
int xacClearCharacter(char *character) __asm__("FUN_082865fc");

void xacGetLanguageCode(void *table, void *key, char *code)
{
    char *found = xacFindLanguageCode(table, key);
    if (!found) {
        code[0] = 0;
    } else {
        xacCopyLanguageCode(code, found, 2);
        code[2] = 0;
    }
}

char *xacFindCharacter(char *text, int character, int limit)
{
    int i = 0;
    while (text && *text) {
        if ((unsigned char)*text == character)
            break;
        text++;
        if (++i > limit)
            return 0;
    }
    return text;
}

void xacCopyRange(char *to, int size, const char *begin, const char *end)
{
    int length = end - begin;
    if (length > size)
        length = size;
    else if (length < 0)
        length = 0;
    strncpy(to, begin, length);
    to[length] = 0;
}

int xacClearText(SXacText *text)
{
    int i = 0;
    if (!text)
        return -1;
    text->m_language = -1;
    text->m_length = 0;
    for (; i < 256; i++)
        xacClearCharacter(text->m_characters[i]);
    return 0;
}

void xacGetCountryCode(void *table, void *key, char *code)
{
    char *found = xacFindCountryCode(table, key);
    if (!found) {
        strcpy(code, s_noCountry);
        return;
    }
    xacCopyCountryCode(code, found, 3);
    code[3] = 0;
}

int xacCopyCharacter(char *to, const char *from)
{
    int i = 0;
    if (!to || !from)
        return -1;
    for (; i < 2; i++)
        to[i] = from[i];
    return 0;
}

int xacClearCharacter(char *character)
{
    int i = 0;
    if (!character)
        return -1;
    for (; i < 2; i++)
        character[i] = 0;
    return 0;
}
