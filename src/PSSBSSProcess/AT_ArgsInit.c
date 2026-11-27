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

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

int AT_ArgsInit(struct ATArgs *a, char *buf, unsigned int size) __asm__("FUN_081581d8");

int AT_ArgsInit(struct ATArgs *a, char *buf, unsigned int size)
{
    int ret = 0;
    struct ATArgHdr h;

    if (a == 0)
        ret = 3;
    else {
        a->buf = 0;
        a->size = 0;
        a->count = 0;
        if (buf == 0)
            ret = 3;
        else if (size <= 15)
            ret = 7;
        else {
            a->buf = buf;
            a->size = size;
            a->count = 0;
            StarRec_PAL_memset(buf, 0, size);
            h.type = 0;
            h.last = 0;
            h.len = 0;
            StarRec_PAL_memcpy(a->buf, &h, sizeof(h));
        }
    }
    return ret;
}
