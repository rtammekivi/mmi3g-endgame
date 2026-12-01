/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char cvc_hexDigits[] __asm__("d_083b7064");

int cvc_isHexDigit(char c) __asm__("FUN_08200e08");
int cvc_parseHex(const char *s) __asm__("FUN_08200e38");

static int cvc_hexValue(char c)
{
    int i;

    for (i = 0; i <= 15; i++) {
        if (cvc_hexDigits[i] == c)
            return i;
    }
    return 0;
}

int cvc_parseHex(const char *s)
{
    int v = 0;

    for (;;) {
        __asm__ ("" : : "r"(s)); if (!cvc_isHexDigit(*s))
            break;
        v = (v << 4) + cvc_hexValue(*s++);
    }
    return v;
}
