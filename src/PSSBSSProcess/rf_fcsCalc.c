/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define FCS_TAB ((const unsigned char *)0x08386e14)

unsigned char rf_fcsCalc(const char *p, unsigned char len) __asm__("FUN_08229c94");

unsigned char rf_fcsCalc(const char *p, unsigned char len)
{
    unsigned char f = 0xff;

    while (len--)
        f = FCS_TAB[(unsigned char)(f ^ *p++)];
    f = ~f;
    return f;
}
