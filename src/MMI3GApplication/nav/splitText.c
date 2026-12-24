/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcspn=0x0804c000 */
unsigned strcspn(const char *text, const char *separators);

char *splitText(char **rest, char *text, const char *separators) __asm__("FUN_09389198");

char *splitText(char **rest, char *text, const char *separators)
{
    int length;
    if (!rest)
        return 0;
    if (!text) {
        text = *rest;
        *rest = 0;
        if (!text)
            return 0;
    }
    length = strcspn(text, separators);
    while (length == 0 && *text) {
        text++;
        length = strcspn(text, separators);
    }
    if (!*text) {
        *rest = 0;
        return 0;
    }
    if (!text[length]) {
        *rest = 0;
    } else {
        char *end = text + length;
        *rest = end + 1;
        *end = 0;
    }
    return text;
}
