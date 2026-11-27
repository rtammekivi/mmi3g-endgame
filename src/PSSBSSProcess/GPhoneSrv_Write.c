/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvIo {
    void *h;
    char pad4[0x2c - 0x4];
    int (*write)(void *h, const char *buf, int len, int ch);
};

struct GPhoneSrv {
    void *phone;
    char pad4[0xc - 0x4];
    struct GPhoneSrvIo *io;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *GPhoneSrv_Status(struct GPhoneSrv *d) __asm__("FUN_0815ab24");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, const char **data, int len) __asm__("FUN_0815b2d0");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch)
{
    char log[128];
    const char *ptr;
    int ret = -201;
    char *q;
    char *e;
    const char *s;

    if (buf != 0) {
        ret = StarRec_PAL_strlen(buf);
        q = log;
        s = GPhoneSrv_Status(d);
        for (e = q + 127; q < e && *s; )
            *q++ = *s++;
        for (s = buf; q < log + 127 && *s; )
            *q++ = *s++;
        *q = 0;
        ptr = buf;
        GPhoneSrv_SendData(d, 17, &ptr, ret + 1);
        d->io->write(d->io->h, buf, ret, ch);
    }
    return ret;
}
