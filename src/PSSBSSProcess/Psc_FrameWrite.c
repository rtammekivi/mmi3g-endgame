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
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
unsigned short Psc_FrameWord5(unsigned char *f) __asm__("FUN_08185c28");
unsigned short Psc_FrameType(unsigned char *f) __asm__("FUN_08185ea8");
unsigned char Psc_FrameChecksum(struct Psc *d, unsigned char *f) __asm__("FUN_081867cc");

int Psc_FrameWrite(struct Psc *d, unsigned char *f) __asm__("FUN_081868d8");

int Psc_FrameWrite(struct Psc *d, unsigned char *f)
{
    unsigned char buf[0x210];
    unsigned int n = 7;
    int send = 1;
    unsigned short len;
    unsigned short type;

    if (f[0x209] != 1) {
        len = Psc_FrameWord5(f);
        if ((unsigned short)(len - 1) <= 0x1fe) {
            StarRec_PAL_memcpy(buf + 7, f + 7, len);
            n = len + 7;
        }
        Psc_FrameChecksum(d, f);
        buf[n] = f[0x207];
        n++;
        type = Psc_FrameType(f);
        if (type != 0x400) {
            if (type != 0x401) {
                d->wait = 1;
                d->retries = 0;
                d->state = 2;
                d->deadline = StarRec_PAL_GetTickCount() + 400;
            } else {
                send = 0;
            }
        } else {
            send = 0;
        }
    } else {
        len = Psc_FrameWord5(f);
        if ((unsigned short)(len - 2) <= 0x1fd) {
            len = len - 1;
            StarRec_PAL_memcpy(buf + 7, f + 7, len);
            n = len + 7;
        }
        buf[n] = f[0x207];
        n++;
    }
    if (send == 1) {
        buf[0] = f[0];
        buf[1] = f[1];
        buf[2] = f[2];
        buf[3] = f[3];
        buf[4] = f[4];
        buf[5] = f[5];
        buf[6] = f[6];
        GPhoneSrv_WriteData(d->srv, (char *)buf, n, d->ch);
    }
    return 0;
}
