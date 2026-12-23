/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
int compareText(const unsigned *text, const unsigned *other, int isCaseIgnored) __asm__("FUN_0935c5c4");

int compareText(const unsigned *text, const unsigned *other, int isCaseIgnored)
{
    if (!text || !*text) {
        if (!other || !*other)
            return 0;
        return -1;
    }
    if (!other || !*other)
        return 1;
    int index = 0;
    do {
        unsigned left = text[index];
        unsigned right = other[index];
        if (isCaseIgnored) {
            if (left >= 'a' && left <= 'z')
                left -= 'a' - 'A';
            if (right >= 'a' && right <= 'z')
                right -= 'a' - 'A';
        }
        if (left < right)
            return -1;
        if (left > right)
            return 1;
        ++index;
    } while (text[index] && other[index]);
    if (text[index] == 0)
        return other[index] == 0 ? 0 : -1;
    else
        return 1;
}
