/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    char padc[0x1018 - 0xc];
    int sync;
    int hdr;
    int done;
    char pad1024[4];
    unsigned int len;
    unsigned int pos;
    unsigned int cnt;
};

int GPhoneSrv_ReadData(struct GPhoneSrv *d, char *buf, unsigned int len, int ch) __asm__("FUN_0815b470");
unsigned char *Psc_FrameBuf(struct Psc *d) __asm__("FUN_08185d8c");
void Psc_ClearFrame(struct Psc *d) __asm__("FUN_08185c48");

unsigned char *Psc_FrameRead(struct Psc *d) __asm__("FUN_08185da0");

unsigned char *Psc_FrameRead(struct Psc *d)
{
    char c = 0;
    int done = 0;
    unsigned char *ret = 0;
    unsigned char *f = Psc_FrameBuf(d);

    while (!done && GPhoneSrv_ReadData(d->srv, &c, 1, d->ch) > 0) {
        if (d->sync == 0 && c == (char)0xaa) {
            d->pos = 0;
            d->sync = 1;
        }
        if (d->sync != 0) {
            if (d->hdr == 0) {
                switch (d->pos) {
                case 0:
                    f[0] = c;
                    break;
                case 1:
                    f[1] = c;
                    break;
                case 2:
                    f[2] = c;
                    d->hdr = 1;
                    d->len = f[1];
                    break;
                }
            } else if (d->done == 0) {
                unsigned int lim = d->len - 2;
                if (*(volatile unsigned int *)&d->len - 1 <= 0x1fe) {
                    if (d->cnt >= lim) {
                        d->done = 1;
                        done = 1;
                        ret = f;
                    } else {
                        f[d->cnt + 3] = c;
                        d->cnt++;
                    }
                } else {
                    Psc_ClearFrame(d);
                    done = 1;
                }
            }
            d->pos++;
        } else {
            done = 1;
            Psc_ClearFrame(d);
        }
    }
    return ret;
}
