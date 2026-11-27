/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fn_endian_val {
    void *vt;
    int len;
    unsigned val;
    int order;
};

int fn_endian_val_len(fn_endian_val *p) __asm__("FUN_08181e60");
int fn_endian_val_len(fn_endian_val *p)
{
    return p->len;
}

void fn_endian_val_set(fn_endian_val *p, unsigned v, int len)
{
    switch (p->order) {
    case 0:
        p->val = v;
        break;
    case 1:
        p->val = (v >> 24) | ((v & 0xff0000) >> 8) | (((v >> 8) & 0xff) << 16) | (v << 24);
        break;
    }
    p->len = len;
}
