typedef struct CCI2 {
    char p[44];
    int w44;
} CCI2;

typedef struct CCC {
    CCI2 *i;
} CCC;

typedef struct CCT {
    CCC *c;
    char p4[12];
    int w16;
    char p20[12];
    int w32;
    int w36;
    int w40;
    int w44;
    int w48;
    int w52;
} CCT;

extern long long cc_divdi3(long long a, long long b) __asm__("__divdi3_i4");

void cc_f29f54(CCT *h) __asm__("FUN_00029f54");

void cc_f29f54(CCT *h)
{
    int q = (int)cc_divdi3((long long)h->w16 * 1000000, (long long)h->c->i->w44);
    h->w52 = h->w32 / q;
}

