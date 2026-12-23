/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strnicmp=0x0804c2bc */
unsigned strlen(const char *text);
int strnicmp(const char *left, const char *right, unsigned size);
int toUpper(int character) __asm__("FUN_08e855f8");

int skipPrefix(const char **text, const char *prefix) __asm__("FUN_08e8546c");
int comparePrefix(const unsigned char *left, const unsigned char *right, int size) __asm__("FUN_08e85630");
int compareNames(const unsigned char *left, const unsigned char *right) __asm__("FUN_08e85694");

int skipPrefix(const char **text, const char *prefix)
{
    if (prefix && text && *text) {
        unsigned size = strlen(prefix);
        if (strnicmp(*text, prefix, size) == 0) {
            *text += size;
            return 1;
        }
    }
    return 0;
}

int comparePrefix(const unsigned char *left, const unsigned char *right, int size)
{
    int difference = 0;
    unsigned char first;
    unsigned char second;
    while (size) {
        first = *left++;
        second = *right++;
        first = toUpper(first);
        second = toUpper(second);
        difference = first - second;
        if (difference != 0 || first == 0)
            break;
        size--;
    }
    return difference;
}

int compareNames(const unsigned char *left, const unsigned char *right)
{
    int difference;
    unsigned char first;
    unsigned char second;
    for (;;) {
        first = *left++;
        second = *right++;
        first = toUpper(first);
        second = toUpper(second);
        difference = first - second;
        if (difference != 0 || first == 0)
            break;
    }
    return difference;
}
