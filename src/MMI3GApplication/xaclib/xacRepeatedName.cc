/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strcpy=0x08048cd0 memmove=0x0804929c */

extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
void *memmove(void *to, const void *from, unsigned size);
unsigned strlen(const char *text);
char *strcpy(char *to, const char *from);
}
int hbMemcmp(const void *first, const void *second, int size) __asm__("FUN_0804b44c");

int xacDropRepeatedPart(char *text, int separator) __asm__("FUN_0828845c");

int xacDropRepeatedPart(char *text, int separator)
{
    char first[256];
    char second[256];
    unsigned start = 0;
    unsigned rest;
    unsigned i;
    unsigned length;
    int kept;
    int total;
    first[0] = 0;
    second[0] = 0;
    rest = 0;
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
                    rest = i;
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
    length = strlen(first);
    kept = 2;
    if (strlen(second) < length) {
        kept = 1;
        length = strlen(second);
    }
    if (length <= 1)
        return 0;
    if (strlen(first) + 1 >= strlen(second))
        kept = 1;
    if (hbMemcmp(first, second, length))
        return 0;
    total = strlen(text);
    if (kept == 1)
        strcpy(text, first);
    else
        strcpy(text, second);
    length = strlen(text);
    if (rest)
        memmove(text + length, text + rest, total - rest + 1);
    return total - strlen(text);
}
