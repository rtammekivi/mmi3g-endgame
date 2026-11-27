/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned short Psc_FrameWord5(unsigned char *f) __asm__("FUN_08185c28");

unsigned short Psc_FrameWord5(unsigned char *f)
{
    unsigned short v = f[5] << 8;
    return v + f[6];
}
