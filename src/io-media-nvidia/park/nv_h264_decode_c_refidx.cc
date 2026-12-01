/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_ref {
    int pic;
    int parity;
};

struct gi_slice {
    char pad[6];
    unsigned char field;
};

struct gi_ctx {
    char pad[8];
    gi_ref list[33];
    char pad110[0x22c - 0x110];
    int mbaff;
    int parity;
    char pad234[0x240 - 0x234];
    int bottom;
    char pad244[0x250 - 0x244];
    gi_slice *slice;
};

int gi_ref_index(gi_ctx *c, int unused, int mode, gi_ref *k) __asm__("FUN_081e3660");
int gi_ref_index(gi_ctx *c, int unused, int mode, gi_ref *k)
{
    if (mode == 0) {
        if (!c->mbaff && c->slice->field) {
            int pic = k->pic;
            int i;
            for (i = 0; i <= 32; i++)
                if (c->list[i].pic == pic)
                    break;
            if ((c->bottom & 1) == k->parity)
                return i * 2;
            return i * 2 + 1;
        }
        int pic = k->pic;
        int i;
        for (i = 0; i <= 32; i++)
            if (c->list[i].pic == pic && c->list[i].parity == k->parity)
                break;
        return i;
    }
    if (mode == 1) {
        if (!c->mbaff) {
            int pic = k->pic;
            int i;
            for (i = 0; i <= 32; i++)
                if (c->list[i].pic == pic)
                    break;
            return i * 2;
        }
        int pic = k->pic;
        int i;
        for (i = 0; i <= 32; i++)
            if (c->list[i].pic == pic && c->list[i].parity == c->parity)
                break;
        return i;
    }
    int pic = k->pic;
    int i;
    for (i = 0; i <= 32; i++)
        if (c->list[i].pic == pic)
            break;
    return i;
}
