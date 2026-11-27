/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Psc_FrameSetType(unsigned char *f, unsigned short v) __asm__("FUN_08186764");

int Psc_FrameSetType(unsigned char *f, unsigned short v)
{
    f[2] = v >> 8;
    f[3] = v;
    return 0;
}
