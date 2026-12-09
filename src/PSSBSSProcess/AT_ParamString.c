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

int AT_ParamString(struct ATArgs *a, unsigned int idx, char *out, unsigned int size, unsigned int *outlen)
    __asm__("FUN_08158330");

int AT_ParamString(struct ATArgs *a, unsigned int idx, char *out, unsigned int size, unsigned int *const outlen)
{
    int ret = 0;
    int more = 1;
    unsigned int off = 0;
    unsigned int i;
    unsigned int type;
    struct ATArgHdr h;

    if (outlen != 0)
        *outlen = 0;
    if (out != 0 && size != 0)
        *out = 0;
    if (a == 0)
        ret = 3;
    else if (a->buf == 0)
        ret = 3;
    else if (a->size <= 15)
        ret = 7;
    else if (out == 0)
        ret = 3;
    else if (size == 0)
        ret = 3;
    else if (outlen == 0)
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
                    if (type != 1)
                        ret = 6;
                    else if ((h.flags & 0x10) == 0)
                        ret = h.len == 0 ? 1 : 2;
                    else if (size < h.len + 1)
                        ret = 4;
                    else {
                        if (h.len != 0) {
                            StarRec_PAL_memcpy(out, a->buf + off + sizeof(h), h.len);
                            *outlen = h.len;
                        }
                        out[h.len] = 0;
                    }
                    more = 0;
                } else {
                    off += h.len + sizeof(h);
                    i--;
                }
            }
        }
    }
    return ret;
}
