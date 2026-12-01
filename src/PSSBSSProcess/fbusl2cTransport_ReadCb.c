/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusRead {
    int type;
    void *data;
    int len;
};

struct fbusl2cTransport {
    char pad000[0x78];
    int state;
    char pad07c[0x84 - 0x7c];
    int timerOn;
    char pad088[0x90 - 0x88];
    unsigned int deadline;
    char pad094[0xbc - 0x94];
    unsigned char rx[672];
    int rxlen;
    char pad360[0x8e8 - 0x360];
    char queue[4];
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");

int fbusl2cTransport_ReadCb(struct fbusRead *r, struct fbusl2cTransport *t) __asm__("FUN_080c1f70");

int fbusl2cTransport_ReadCb(struct fbusRead *r, struct fbusl2cTransport *t)
{
    register struct fbusRead *rp __asm__("r6") = r;
    int len;

    __asm__ ("" : "+r"(rp));
    if (r == 0)
        return 1;
    if (t == 0)
        return 1;
    {
        if (r->type == 5) {
            len = r->len;
            if (r->data != 0) {
                if (len > 672)
                    return 1;
                if (len > 672 - t->rxlen)
                    return 1;
                memcpy(t->rx + t->rxlen, r->data, len);
                t->rxlen += len;
                t->state = 2;
                t->timerOn = 1;
                t->deadline = GPhoneTimer_Deadline(500);
            }
        } else
            MsgQ_Put(t->queue, rp);
    }
    return 1;
}
