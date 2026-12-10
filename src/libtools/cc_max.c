typedef struct CCC {
    char p0[32];
    int w32;
    int w36;
    int w40;
} CCC;

typedef struct CCL {
    CCC **ch;
    int n;
} CCL;

extern long long cc_divdi3(long long a, long long b) __asm__("__divdi3_i4");

int cc_max(CCL *l) __asm__("FUN_00029dc0");

int cc_max(CCL *l)
{
    int max = 0;
    int i = 0;
    while (i < l->n) {
        CCC *c = l->ch[i];
        int v = (int)cc_divdi3((long long)c->w32 * 1000000, (long long)c->w40);
        if (v > max)
            max = v;
        i++;
    }
    return max;
}

