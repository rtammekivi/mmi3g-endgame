/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATArgs {
    char *buf;
    unsigned int size;
    int count;
};

struct ATArgHdr {
    unsigned int type : 4;
    unsigned int last : 1;
    unsigned int rsv : 27;
    unsigned int len;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

int AT_ArgsAppendInt(struct ATArgs *a, int v) __asm__("FUN_08158454");

int AT_ArgsAppendInt(struct ATArgs *a, int v)
{
    int more = 1;
    unsigned int off = 0;
    int ret = 0;
    unsigned int type;
    struct ATArgHdr h;

    if (a == 0 || a->buf == 0)
        ret = 3;
    else if (a->size <= 15)
        ret = 7;
    else
        while (more == 1) {
            if (off + sizeof(h) > a->size) {
                ret = 4;
                more = 0;
            } else {
                StarRec_PAL_memcpy(&h, a->buf + off, sizeof(h));
                type = h.type;
                if (type == 0) {
                    if (off + 2 * sizeof(h) + sizeof(v) <= a->size) {
                        h.type = 2;
                        h.last = 1;
                        h.len = sizeof(v);
                        StarRec_PAL_memcpy(a->buf + off, &h, sizeof(h));
                        StarRec_PAL_memcpy(a->buf + off + sizeof(h), &v, sizeof(v));
                        h.type = 0;
                        h.last = 0;
                        h.len = type;
                        StarRec_PAL_memcpy(a->buf + off + sizeof(h) + sizeof(v), &h, sizeof(h));
                        a->count++;
                    } else
                        ret = 4;
                    more = 0;
                } else
                    off += h.len + sizeof(h);
            }
        }
    return ret;
}
