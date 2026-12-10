typedef struct CCV {
    char pad[60];
    long long (*fn)(void *h);
} CCV;

typedef struct CCI {
    CCV *v;
    char p4[28];
    int w32;
    int w36;
    int w40;
    char p44[8];
    int w52;
    char p56[8];
    char p64[36];
    long long b100;
    char p108[32];
    long long acc140;
} CCI;

extern void cc_f29ed8(CCI *h, long long t) __asm__("FUN_00029ed8");
extern long long cc_divdi3(long long a, long long b) __asm__("__divdi3_i4");

int cc_igps(CCI *h, int *out) __asm__("StarRec_CC_InputGetProcessedSamples");

int cc_igps(CCI *h, int *out)
{
    long long p;
    long long q;
    long long t = h->v->fn(h);
    cc_f29ed8(h, t);
    p = h->b100 * (long long)h->w32;
    q = (int)cc_divdi3((long long)(h->w52 + h->w36) * h->w40, 1000000);
    p -= q;
    *out = (int)p - (int)h->acc140;
    h->acc140 = p;
    return 0;
}
