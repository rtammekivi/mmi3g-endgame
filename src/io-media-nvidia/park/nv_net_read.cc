/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct hb_src {
    char x0[48];
    unsigned long long pos;
};

int hb_src_request(hb_src *s) __asm__("FUN_08248c60");
int hb_src_fetch(hb_src *s, void *buf, unsigned *n) __asm__("FUN_082482c0");

int hb_src_read(hb_src *s, unsigned n, int a, void *buf, unsigned long long *out) __asm__("FUN_08248040");
int hb_src_read(hb_src *s, unsigned n, int a, void *buf, unsigned long long *out)
{
    *out = 0;
    int r = hb_src_request(s);
    if (__builtin_expect(r < 0, 1))
        return r;
    unsigned len = n;
    r = hb_src_fetch(s, buf, &len);
    s->pos += len;
    *out = len;
    return r;
}
