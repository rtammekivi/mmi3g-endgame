/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define FCS_TAB ((const unsigned char *)0x08386e14)

int rf_fcsCheck(const char *p, unsigned char len, unsigned char fcs) __asm__("FUN_08229cd0");

int rf_fcsCheck(const char *p, unsigned char len, unsigned char fcs)
{
    register unsigned int c __asm__("r6") = fcs;
    unsigned char f = 0xff;

    while (len--)
        f = FCS_TAB[(unsigned char)(f ^ *p++)];
    return FCS_TAB[c ^ f] == 0xcf;
}
