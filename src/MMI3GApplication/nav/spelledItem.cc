/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */

int isReadable(int id) __asm__("FUN_08edb8b8");
const int *speechItem(int item) __asm__("FUN_082ac480");
const char *spelledText(const int *item) __asm__("FUN_082abf08");
int spellItem(char *target, unsigned int size, int unused, int item) __asm__("FUN_082ac574");

static inline int isEither(int first, int second)
{
    return first | second;
}

int spellItem(char *target, unsigned int size, int unused, int item)
{
    if (isEither(!target, size <= 1))
        return 0;
    *target = 0;
    const int *entry = speechItem(item);
    const char *text = spelledText(entry);
    if (!text)
        return 0;
    if (!isReadable(*entry))
        return 0;
    int isFirst = 1;
    while (*text) {
        if (!isFirst) {
            if (size <= 1)
                return 0;
            *target++ = ' ';
            size--;
            *target = 0;
        }
        if (size <= 1)
            return 0;
        *target++ = *text++;
        size--;
        *target = 0;
        isFirst = 0;
    }
    return 1;
}
