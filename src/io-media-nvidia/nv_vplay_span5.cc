/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gl_Rec {
    unsigned int len;
    char pad[32];
};

struct gl_Dev {
    char pad[128];
    gl_Rec rec5[8];
    gl_Rec rec7[8];
};

int gl_dev_span5(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end) __asm__("FUN_08209500");
int gl_dev_span5(gl_Dev *d, int a, unsigned int i, unsigned int s, unsigned int e, unsigned int *start, unsigned int *end)
{
    if (a == 5) {
        unsigned int base = 0;
        unsigned int last = d->rec5[i].len - 1;
        for (unsigned int j = 0; j < i; j++) {
            unsigned int n = d->rec5[j].len;
            base += n;
            last += n;
        }
        if (!(((s <= last) & (base <= e)) != 0))
            return 0;
        if (__builtin_expect(s >= base, 1))
            s -= base;
        else {
            __asm__ ("" : : "r" (s));
            s = 0;
        }
        *start = s;
        __asm__ volatile ("");
        if (__builtin_expect(e > last, 0)) {
            *end = d->rec5[i].len - 1;
            return 1;
        }
        __asm__ ("");
        e -= base;
    } else {
        if (i)
            return 0;
        *start = s;
    }
    *end = e;
    return 1;
}
