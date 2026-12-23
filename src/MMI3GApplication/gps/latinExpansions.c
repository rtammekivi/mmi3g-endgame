/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STextEncodingFunctions;

struct STextEncoding {
    const struct STextEncodingFunctions *m_functions;
    int m_language;
};

struct SCharacterExpansion {
    unsigned char m_characters[4];
};

struct SCharacterExpansions {
    struct SCharacterExpansion m_common;
    struct SCharacterExpansion m_languages[4];
};

extern const struct SCharacterExpansions characterExpansions[] __asm__("d_0986f92c");
int latinExpand(const struct STextEncoding *encoding, const char *text, char *buffer, int size) __asm__("FUN_08e7f880");
int latinExpandForLanguage(const struct STextEncoding *encoding, const char *text, char *buffer, int size) __asm__("FUN_08e7f904");

int latinExpandForLanguage(const struct STextEncoding *encoding, const char *text, char *buffer, int size)
{
    char *start;
    if (text == 0 || buffer == 0 || size <= 0)
        return 0;
    size--;
    start = buffer;
    while (size > 0 && *text) {
        unsigned char code = *text;
        unsigned char character = characterExpansions[code].m_languages[encoding->m_language].m_characters[0];
        if (character) {
            *buffer++ = character;
            character = characterExpansions[code].m_languages[encoding->m_language].m_characters[1];
            if (character)
                *buffer++ = character;
        }
        text++;
        size--;
    }
    *buffer++ = 0;
    return *text ? start - buffer : buffer - start;
}

int latinExpand(const struct STextEncoding *encoding, const char *text, char *buffer, int size)
{
    char *start;
    if (text == 0 || buffer == 0 || size <= 0)
        return 0;
    size--;
    start = buffer;
    while (size > 0 && *text) {
        unsigned char code = *text;
        unsigned char character = characterExpansions[code].m_common.m_characters[0];
        if (character) {
            *buffer++ = character;
            character = characterExpansions[code].m_common.m_characters[1];
            if (character)
                *buffer++ = character;
        }
        text++;
        size--;
    }
    *buffer++ = 0;
    return *text ? start - buffer : buffer - start;
}
