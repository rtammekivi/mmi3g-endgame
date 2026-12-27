/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
int toUpper(int c) __asm__("FUN_08e855f8");
int compareFilename(const char *pattern, const char *name) __asm__("FUN_08e992c4");

int compareFilename(const char *pattern, const char *name)
{
    if (!pattern || !name)
        return -1;
    const char *starPattern = 0;
    const char *starName = 0;
    const char *n = name;
    const char *p = pattern;
    while (*n) {
        if (*p == '*') {
            p++;
            starPattern = p;
            starName = n;
        } else if (*p == '?') {
            n++;
            p++;
        } else {
            if (toUpper(*p) == toUpper(*n)) {
                p++;
                n++;
            } else if (starPattern) {
                p = starPattern;
                n = ++starName;
            } else {
                return 1;
            }
        }
    }
    if (!*p)
        return 0;
    if (*p == '*' && !p[1])
        return 0;
    return 1;
}
