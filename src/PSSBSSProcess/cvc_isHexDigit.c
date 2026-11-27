/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char cvc_hexDigits[] __asm__("d_083b7064");

int cvc_isHexDigit(char c) __asm__("FUN_08200e08");

int cvc_isHexDigit(char c)
{
    int i;

    for (i = 0; i <= 15; i++) {
        if (cvc_hexDigits[i] == c)
            return 1;
    }
    return 0;
}
