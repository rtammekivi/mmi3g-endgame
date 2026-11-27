/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATArgs {
    char *buf;
    unsigned int size;
    unsigned int count;
};

struct ATArgHdr {
    unsigned int flags;
    unsigned int len;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

int AT_ParamInt(struct ATArgs *a, unsigned int idx, int *out) __asm__("FUN_0815852c");

int AT_ParamInt(struct ATArgs *a, unsigned int idx, int *out)
{
    int ret = 0;
    unsigned int off = 0;
    int more = 1;
    unsigned int i;
    unsigned int type;
    struct ATArgHdr h;

    if (out != 0)
        *out = 0;
    if (a == 0)
        ret = 3;
    else if (a->buf == 0)
        ret = 3;
    else if (a->size <= 15)
        ret = 7;
    else if (out == 0)
        ret = 3;
    else if (idx >= a->count)
        ret = 5;
    else if (a->count == 0)
        ret = 5;
    else {
        i = a->count - 1;
        while (more == 1) {
            if (off + sizeof(h) > a->size) {
                more = 0;
                ret = 5;
            } else {
                StarRec_PAL_memcpy(&h, a->buf + off, sizeof(h));
                type = h.flags & 0xf;
                if (type == 0) {
                    more = 0;
                    ret = 5;
                } else if (idx == i) {
                    if (type != 2)
                        ret = 6;
                    else if ((h.flags & 0x10) == 0)
                        ret = h.len == 0 ? 1 : 2;
                    else if (h.len != 4)
                        ret = 2;
                    else {
                        StarRec_PAL_memcpy(out, a->buf + off + sizeof(h), 4);
                    }
                    more = 0;
                } else {
                    i--;
                    off += h.len + sizeof(h);
                }
            }
        }
    }
    return ret;
}
