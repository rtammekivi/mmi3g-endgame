/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pc_info {
    void *vt;
    void *owner;
    unsigned cur;
    unsigned short flags;
    char pad14[10];
    unsigned x24;
    char pad28[4];
    unsigned srch[10];

    int sector(int i, unsigned *out) __asm__("FUN_0826c6a0");
};

int pc_info::sector(int i, unsigned *out)
{
    int ret;
    unsigned v = srch[i];
    unsigned o = v & 0x7fffffff;
    if (o != 0x7fffffff) {
        if (v >> 31 & 1)
            *out = cur - o;
        else
            *out = cur + o;
        ret = 1;
    } else
        ret = 0;
    return ret;
}
