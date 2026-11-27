/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

static inline bool hb_failed(int r)
{
    return r < 0;
}

struct hb_src {
    char x0[32];
    unsigned avail;
    unsigned off;
    unsigned char *buf;
    int eof;
    char x48[16];
    int buffered;
    unsigned size;

    int Raw(void *dst, unsigned *n) __asm__("FUN_082480c0");
    int Fetch(void *dst, unsigned *n) __asm__("FUN_082482c0");
};

int hb_src::Fetch(void *dst, unsigned *n)
{
    if (!buffered)
        return Raw(dst, n);
    unsigned done = 0;
    unsigned want = *n;
    if (eof && __builtin_expect(!avail, 0)) {
        *n = done;
        return 0x8000001c;
    }
    while (want) {
        if (!avail) {
            avail = size;
            int r = Raw(buf, &avail);
            if (hb_failed(r)) {
                eof = 1;
                *n = 0;
                avail = 0;
                return r;
            }
            if (size != avail)
                eof = 1;
            off = 0;
        }
        if (want <= avail) {
            memcpy((char *)dst + done, buf + off, want);
            off += want;
            avail -= want;
            return 0;
        }
        if (eof) {
            memcpy((char *)dst + done, buf + off, avail);
            done += avail;
            *n = done;
            off = 0;
            avail = 0;
            return 0x8000001c;
        }
        memcpy((char *)dst + done, buf + off, avail);
        unsigned a = avail;
        off += a;
        want -= a;
        avail = 0;
        done += a;
    }
    return 0;
}
