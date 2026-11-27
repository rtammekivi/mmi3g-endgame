/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned char sermux_crctable[256] __asm__("d_08350d90");

unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");

unsigned char Sermux_CalcFCS(const unsigned char *p, int len)
{
    unsigned char fcs = 0xff;

    for (; len != 0; len--)
        fcs = sermux_crctable[fcs ^ *p++];
    return ~fcs;
}
