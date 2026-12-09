/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

enum __attribute__((packed)) PscAckLen { PSC_ACK_LEN = 4 };
enum __attribute__((packed)) PscAckStatus { PSC_ACK_OK, PSC_ACK_BAD };

struct PscAck {
    unsigned char sync;
    unsigned char dir;
    enum PscAckLen len;
    enum PscAckStatus status;
    unsigned char hdr[3];
    unsigned char data[0x202];
    unsigned char end;
    unsigned char pad[6];
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    char padc[0x7c8 - 0xc];
    unsigned char frame[0x210];
    char pad9d8[0x1018 - 0x9d8];
    int sync;
    int hdr;
    int done;
    unsigned char csum;
    char pad1025[3];
    unsigned int len;
    unsigned int pos;
    unsigned int cnt;
};

int GPhoneSrv_ReadData(struct GPhoneSrv *d, char *buf, unsigned int len, int ch) __asm__("FUN_0815b470");
unsigned char *Psc_FrameBuf(struct Psc *d) __asm__("FUN_08185d8c");
void Psc_ClearFrame(struct Psc *d) __asm__("FUN_08185c48");
unsigned short Psc_FrameWord5(unsigned char *f) __asm__("FUN_08185c28");
unsigned short Psc_FrameType(unsigned char *f) __asm__("FUN_08185ea8");
int Psc_FrameWrite(struct Psc *d, unsigned char *f) __asm__("FUN_081868d8");

unsigned char *Psc_FrameReadAck(struct Psc *d) __asm__("FUN_08186d7c");

unsigned char *Psc_FrameReadAck(struct Psc *d)
{
    char c = 0;
    struct PscAck ack;
    int done = 0;
    unsigned char *ret = 0;
    unsigned char *f = Psc_FrameBuf(d);
    unsigned short type;

    while (!done && GPhoneSrv_ReadData(d->srv, &c, 1, d->ch) > 0) {
        if (d->sync == 0 && c == (char)0xaa) {
            d->pos = 0;
            d->sync = 1;
        }
        if (d->sync == 0)
            continue;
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
                break;
            case 3:
                f[3] = c;
                break;
            case 4:
                f[4] = c;
                break;
            case 5:
                d->frame[5] = c;
                break;
            case 6:
                d->frame[6] = c;
                d->hdr = 1;
                d->len = Psc_FrameWord5(f);
                break;
            }
            d->csum ^= c;
        } else if (d->done == 0) {
            unsigned int lim = d->len - 1;
            unsigned int n = *(volatile unsigned int *)&d->len;

            if (n == 0) {
                d->done = 1;
                done = 1;
            } else if (n <= 0x1ff) {
                if (d->cnt >= lim) {
                    f[0x207] = c;
                    d->done = 1;
                    done = 1;
                } else {
                    f[d->cnt + 7] = c;
                    d->csum ^= c;
                    d->cnt++;
                }
            } else {
                Psc_ClearFrame(d);
                done = 1;
            }
        }
        d->pos++;
    }
    if (d->done != 0) {
        ack.sync = 0xaa;
        ack.dir = 1;
        ack.hdr[0] = f[4];
        ack.hdr[1] = 0;
        ack.hdr[2] = 0;
        ack.end = 0;
        if (d->csum == f[0x207]) {
            ack.len = PSC_ACK_LEN;
            *(_Bool *)&f[0x209] = 1;
            ack.status = PSC_ACK_OK;
            ret = f;
        } else {
            *(_Bool *)&f[0x209] = 0;
            ack.len = PSC_ACK_LEN;
            ack.status = PSC_ACK_BAD;
        }
        type = Psc_FrameType(d->frame);
        if (type != 0x400)
            if (type != 0x401)
                Psc_FrameWrite(d, (unsigned char *)&ack);
    }
    return ret;
}
