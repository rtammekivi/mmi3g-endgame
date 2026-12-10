int utf8_units(const char *s, int *n) __asm__("FUN_0001f924");

int utf8_units(const char *s, int *n)
{
    *n = 1;
    while (*s) {
        signed char c = *s++;
        *n += c < 0 ? 2 : 1;
    }
    return 0;
}
