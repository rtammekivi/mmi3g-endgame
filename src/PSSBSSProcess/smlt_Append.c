/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_buf {
    int f0;
    int f4;
    unsigned short len;
    char pad[6];
    unsigned char *data;
};

struct smlt_ev {
    int f0;
    int f4;
    struct smlt_buf *b;
};

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

int smlt_Append(struct smlt_ev *ev, const void *src, unsigned short n) __asm__("FUN_080b43cc");

int smlt_Append(struct smlt_ev *ev, const void *src, unsigned short n)
{
    struct smlt_buf *b = ev->b;

    bt_memcpy(b->data + b->len, src, n);
    b->len += n;
    return 32;
}
