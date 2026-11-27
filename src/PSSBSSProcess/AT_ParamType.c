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

int AT_ParamType(struct ATArgs *a, unsigned int idx, unsigned int *type) __asm__("FUN_08158650");

int AT_ParamType(struct ATArgs *a, unsigned int idx, unsigned int *type)
{
    int ret = 0;
    unsigned int off = 0;
    int more = 1;
    unsigned int i;
    unsigned int t;
    struct ATArgHdr h;

    if (type != 0)
        *type = 0;
    if (a == 0)
        ret = 3;
    else if (a->buf == 0)
        ret = 3;
    else if (a->size <= 15)
        ret = 7;
    else if (type == 0)
        ret = 3;
    else if (idx >= a->count)
        ret = 5;
    else if (a->count == 0)
        ret = 5;
    else {
        i = a->count - 1;
        while (more == 1) {
            if (off + sizeof(h) > a->size) {
                ret = 5;
                more = 0;
            } else {
                StarRec_PAL_memcpy(&h, a->buf + off, sizeof(h));
                t = h.flags & 0xf;
                if (t != 0) {
                    if (i == idx) {
                        *type = t;
                        more = 0;
                    } else {
                        i--;
                        off += h.len + sizeof(h);
                    }
                } else {
                    more = 0;
                    ret = 5;
                }
            }
        }
    }
    return ret;
}
