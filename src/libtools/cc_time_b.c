typedef struct CCC CCC;

typedef struct CCT {
    CCC *c;
    char p4[28];
    int w32;
    int w36;
    int w40;
    int w44;
    int w48;
    int w52;
} CCT;

typedef struct CCQ {
    long long v;
    int w8;
    int w12;
} CCQ;

extern long long cc_divdi3(long long a, long long b) __asm__("__divdi3_i4");
extern void cc_f29e30(CCT *h, long long *out) __asm__("FUN_00029e30");
extern int cc_f29c08(CCC *c, long long t, long long q) __asm__("FUN_00029c08");

void cc_f29fac(CCT *h, CCQ *q) __asm__("FUN_00029fac");

void cc_f29fac(CCT *h, CCQ *q)
{
    long long t;
    int s;
    cc_f29e30(h, &t);
    s = (int)cc_divdi3((long long)h->w32 * 2000000, (long long)h->w40);
    s += h->w52;
    if (q != 0 && q->w12 != 0)
        s += cc_f29c08(h->c, t, q->v) - q->w8;
    h->w48 = s;
}
