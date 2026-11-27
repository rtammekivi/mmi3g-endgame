/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned short Psc_FrameType(unsigned char *f) __asm__("FUN_08185ea8");

unsigned short Psc_FrameType(unsigned char *f)
{
    unsigned short v = f[2] << 8;
    return v + f[3];
}
