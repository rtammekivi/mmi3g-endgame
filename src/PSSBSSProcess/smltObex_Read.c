/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smltObex_buf {
    int f0;
    int f4;
    unsigned short len;
    unsigned short pos;
    int f12;
    char *data;
};

struct smltObex_link {
    int f0;
    int final;
};

struct smltObex {
    struct smltObex_buf *buf;
    struct smltObex_link *link;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

int smltObex_Read(struct smltObex *h, void *dst, unsigned short *len, int *more) __asm__("FUN_080b4404");

int smltObex_Read(struct smltObex *h, void *dst, unsigned short *len, int *more)
{
    struct smltObex_buf *b = h->buf;
    unsigned int n;

    if (b != 0) {
        n = b->len - b->pos;
        if (n > *len)
            n = *len;
        bt_memcpy(dst, b->data + b->pos, n);
        b->pos += n;
        if (b->pos >= b->len)
            *more = h->link->final;
        else
            *more = 1;
        *len = n;
    } else {
        *more = 0;
        *len = 0;
    }
    return 32;
}
