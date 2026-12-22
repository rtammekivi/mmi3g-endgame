/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
extern "C" {
unsigned int strlen(const char *s) __asm__("FUN_0804cc08");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");
char *strcat(char *d, const char *s) __asm__("FUN_0804a8ec");
}

struct SSpokenText {
    int m_id;
    char m_text[256];
};

extern const char s_space[] __asm__("s_094666a4");

int joinText(SSpokenText *spoken, int id, const char *text, int isInFront) __asm__("FUN_082baa60");

int joinText(SSpokenText *spoken, int id, const char *text, int isInFront)
{
    char joined[256];
    if (id != spoken->m_id)
        return -1;
    unsigned int length = strlen(spoken->m_text);
    if (length + strlen(text) > 253)
        return -2;
    if (isInFront) {
        strcpy(joined, text);
        length = strlen(joined);
        if (length && joined[length] != ' ')
            strcat(joined, s_space);
        strcat(joined, spoken->m_text);
        strcpy(spoken->m_text, joined);
    } else {
        if (length && spoken->m_text[length] != ' ')
            strcat(spoken->m_text, s_space);
        strcat(spoken->m_text, text);
    }
    return strlen(spoken->m_text);
}
