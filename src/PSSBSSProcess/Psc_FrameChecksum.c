/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc;

unsigned short Psc_FrameWord5(unsigned char *f) __asm__("FUN_08185c28");
int Psc_FrameSetWord5(unsigned char *f, unsigned short v) __asm__("FUN_081867ac");

unsigned char Psc_FrameChecksum(struct Psc *d, unsigned char *f) __asm__("FUN_081867cc");

unsigned char Psc_FrameChecksum(struct Psc *d, unsigned char *f)
{
    unsigned short n;
    unsigned char cs;
    unsigned short i;

    n = Psc_FrameWord5(f) + 1;
    Psc_FrameSetWord5(f, n);
    cs = f[0];
    cs ^= f[1];
    cs ^= f[2];
    cs ^= f[3];
    cs ^= f[4];
    cs ^= f[5];
    cs ^= f[6];
    if ((unsigned short)(n - 2) <= 0xfc) {
        for (i = 0; i <= n; i++)
            cs ^= *(unsigned char *)(i + (unsigned int)f + 7);
    }
    f[0x207] = cs;
    f[0x209] = 1;
    return cs;
}
