/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef struct CAbbreviationReader CAbbreviationReader;

const char *copyWord(CAbbreviationReader *reader, const char *text, char *word, int size) __asm__("FUN_09384598");

static inline int isBlank(int character)
{
    return character == '\t' || character == ' ';
}

const char *copyWord(CAbbreviationReader *reader, const char *text, char *word, int size)
{
    const char *end = 0;
    if (text && word) {
        while (*text && isBlank(*text))
            text++;
        if (*text && *text != '\t' && *text != ' ') {
            for (;;) {
                *word++ = *text++;
                if (--size == 0)
                    break;
                if (!*text)
                    break;
                if (*text == '\t')
                    break;
                if (*text == ' ')
                    break;
            }
            *word = 0;
            end = text;
        }
    }
    return end;
}
