/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void obex_poolPut(void *p) __asm__("FUN_081e6194");
int obex_l2Send(void *l, void *hdr, int n) __asm__("FUN_081f3ee8");

struct obex_buf {
    char pad0[8];
    unsigned char *data;
    unsigned short len;
    char pade[0x11];
    unsigned char f1f;
};

int obex_trSend(void *l, unsigned char *p, int n) __asm__("FUN_081e6db8");

int obex_trSend(void *l, unsigned char *p, int n)
{
    struct obex_buf *b = (struct obex_buf *)(p - 60);
    int ret;

    b->len = n;
    b->data = p;
    b->f1f = 0;
    ret = obex_l2Send(l, b, n);
    if (ret != 2)
        obex_poolPut(p);
    return ret;
}
