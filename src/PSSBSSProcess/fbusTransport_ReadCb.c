/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusRead {
    int type;
    void *data;
    int len;
};

struct fbusTransport {
    char pad000[0x60];
    int state;
    char pad064[0x9c - 0x64];
    unsigned char rx[700];
    int rxlen;
    char pad35c[0x8e4 - 0x35c];
    char queue[4];
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");

int fbusTransport_ReadCb(struct fbusRead *r, struct fbusTransport *t) __asm__("FUN_080c2de4");

int fbusTransport_ReadCb(struct fbusRead *r, struct fbusTransport *t)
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
                if (len > 700)
                    return 1;
                if (len > 700 - t->rxlen)
                    return 1;
                memcpy(t->rx + t->rxlen, r->data, len);
                t->rxlen += len;
                t->state = 2;
            }
        } else
            MsgQ_Put(t->queue, rp);
    }
    return 1;
}
