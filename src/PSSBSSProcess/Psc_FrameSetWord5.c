/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Psc_FrameSetWord5(unsigned char *f, unsigned short v) __asm__("FUN_081867ac");

int Psc_FrameSetWord5(unsigned char *f, unsigned short v)
{
    f[5] = v >> 8;
    f[6] = v;
    return 0;
}
