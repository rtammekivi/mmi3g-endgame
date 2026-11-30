/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
const char *io_nextComponent(char *dst, const char *src) __asm__("FUN_081d7fe4");

const char *io_nextComponent(char *dst, const char *src)
{
    char c = 1;

    if (*src == 0)
        return 0;
    while (c != 0) {
        c = *src;
        *dst = c;
        if (c == 0)
            return src;
        src++;
        if (c == '/') {
            *dst = 0;
            return src;
        }
        dst++;
    }
    return 0;
}
