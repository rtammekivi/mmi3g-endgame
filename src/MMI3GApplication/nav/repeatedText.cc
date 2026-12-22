/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
extern "C" {
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");
void *memmove(void *d, const void *s, unsigned int n) __asm__("FUN_0804929c");
unsigned int strlen(const char *s) __asm__("FUN_0804cc08");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");
int strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_0804b44c");
}

int removeRepetition(char *text, int separator) __asm__("FUN_0829bf84");

int removeRepetition(char *text, int separator)
{
    char first[256];
    char second[256];
    unsigned int start = 0;
    first[0] = 0;
    second[0] = 0;
    unsigned int end = 0;
    unsigned int i;
    for (i = 0; i < strlen(text); i++) {
        if (text[i] == separator) {
            if (!first[0]) {
                memcpy(first, text + start, i);
                first[i] = 0;
                start = i + 1;
            } else if (!second[0]) {
                memcpy(second, text + start, i - start);
                second[i - start] = 0;
                if (strlen(text) > i)
                    end = i;
                break;
            }
        }
    }
    if (!start)
        return 0;
    if (i > start && !second[0]) {
        memcpy(second, text + start, i - start);
        second[i - start] = 0;
    }
    int kept = 2;
    unsigned int length = strlen(first);
    if (strlen(second) < length) {
        length = strlen(second);
        kept = 1;
    }
    if (strlen(first) + 1 >= strlen(second))
        kept = 1;
    if (length > 1 && !strncmp(first, second, length)) {
        int oldLength = strlen(text);
        if (kept == 1)
            strcpy(text, first);
        else
            strcpy(text, second);
        length = strlen(text);
        if (end)
            memmove(text + length, text + end, oldLength - end + 1);
        return oldLength - strlen(text);
    }
    return 0;
}
