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

int AT_ArgsAppendString(struct ATArgs *a, const char *s, unsigned int n) __asm__("FUN_08158244");

int AT_ArgsAppendString(struct ATArgs *a, const char *s, unsigned int n)
{
    int more = 1;
    unsigned int off = 0;
    int ret = 0;
    unsigned int type;
    unsigned int end;
    struct ATArgHdr h;

    if (a == 0)
        ret = 3;
    else if (a->buf == 0)
        ret = 3;
    else if (a->size <= 15) {
        ret = 7;
        __asm__ volatile ("" : : "r" (ret));
        __asm__ volatile ("" : : "r" (n));
    } else if (s == 0)
        ret = 3;
    else
        while (more == 1) {
            if (off + sizeof(h) > a->size) {
                ret = 4;
                more = 0;
            } else {
                StarRec_PAL_memcpy(&h, a->buf + off, sizeof(h));
                type = h.type;
                if (type == 0) {
                    if ((end = off + n) + 2 * sizeof(h) > a->size) {
                        ret = 4;
                        more = 0;
                    } else {
                        h.type = 1;
                        h.last = 1;
                        h.len = n;
                        StarRec_PAL_memcpy(a->buf + off, &h, sizeof(h));
                        if (n != 0)
                            StarRec_PAL_memcpy(a->buf + off + sizeof(h), s, n);
                        h.type = 0;
                        h.last = 0;
                        h.len = type;
                        StarRec_PAL_memcpy(a->buf + end + sizeof(h), &h, sizeof(h));
                        a->count++;
                        more = 0;
                    }
                } else
                    off += h.len + sizeof(h);
            }
        }
    return ret;
}
