/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcpy=0x08048cd0 strcat=0x0804a8ec strlen=0x0804cc08 */
extern "C" char *strcpy(char *to, const char *from);
extern "C" char *strcat(char *to, const char *from);
extern "C" unsigned int strlen(const char *text);

struct SSpeechBuffer {
    char *m_start;
    char *m_end;
    int m_free;
    char m_isReady;
    char m_text[511];
};


extern const char argumentText[] __asm__("s_0946abb8");

int moveSpeech(SSpeechBuffer *speech, int hasPrefix) __asm__("FUN_082d2ed0");

int moveSpeech(SSpeechBuffer *speech, int hasPrefix)
{
    char text[516];
    if (!speech)
        return -1;
    if (speech->m_start == speech->m_end)
        return 0;
    if (!hasPrefix || !speech->m_isReady) {
        speech->m_start[-1] = ' ';
        speech->m_start = speech->m_end;
        if (speech->m_free) {
            speech->m_end++;
            speech->m_free--;
            speech->m_start = speech->m_end;
            *speech->m_end = 0;
        }
    } else {
        strcpy(text, speech->m_start);
        if (speech->m_isReady && speech->m_text[0] != ' ')
            strcat(text, argumentText);
        strcat(text, speech->m_text);
        unsigned int length = strlen(text);
        if (length <= 511) {
            strcpy(speech->m_text, text);
            speech->m_start = &speech->m_text[length + 1];
            speech->m_end = speech->m_start;
            int rest = 510 - length;
            if (rest > 0)
                speech->m_free = rest;
            else
                speech->m_free = 0;
        }
    }
    if (!speech->m_isReady)
        speech->m_isReady = 2;
    return 1;
}
