/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    char padc[0x1010 - 0xc];
    unsigned char wait;
    unsigned char retries;
    unsigned char state;
    char pad1013;
    unsigned int deadline;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch) __asm__("FUN_0815ca70");


int Psc_FrameSend(struct Psc *d, unsigned char *f) __asm__("FUN_08186868");

int Psc_FrameSend(struct Psc *d, unsigned char *f)
{
    unsigned char buf[0x210];
    register char c __asm__ ("r2");
    unsigned int n;
    char a;

    if (f[1] > 2)
        StarRec_PAL_memcpy(buf + 3, f + 3, f[1] - 2);
    a = f[0];
    c = f[1];
    buf[0] = a;
    buf[1] = c;
    n = (unsigned char)c + 1;
    buf[2] = f[2];
    GPhoneSrv_WriteData(d->srv, (char *)buf, n, d->ch);
    return 0;
}
