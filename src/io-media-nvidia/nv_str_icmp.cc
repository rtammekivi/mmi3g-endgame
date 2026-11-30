/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Touptab=0x083805a4 */
extern "C" const short *_Touptab;

static inline int fm_up(int c)
{
    return _Touptab[c];
}

char *fm_strupr(char *s)
{
    char *p = s;
    while (*p) {
        *p = fm_up(*p);
        p++;
    }
    return s;
}

int fm_stricmp(const char *a, const char *b) __asm__("FUN_08180f40");
int fm_stricmp(const char *a, const char *b)
{
    while (fm_up(*a) == fm_up(*b)) {
        if (*a == 0)
            return 0;
        a++;
        b++;
    }
    return fm_up((unsigned char)*a) - fm_up((unsigned char)*b);
}

int fm_wcsicmp(const unsigned short *a, const unsigned short *b) __asm__("FUN_08180fc0");
int fm_wcsicmp(const unsigned short *a, const unsigned short *b)
{
    while (fm_up(*a) == fm_up(*b)) {
        if (*a == 0)
            return 0;
        a++;
        b++;
    }
    return fm_up(*a) - fm_up(*b);
}

int fm_wcsnicmp(const unsigned short *a, const unsigned short *b, int n)
{
    while (fm_up(*a) == fm_up(*b)) {
        if (*a == 0)
            return 0;
        if (--n == 0)
            break;
        a++;
        b++;
    }
    return fm_up(*a) - fm_up(*b);
}

struct FmNamed {
    void *vptr;
    int x4;
    int x8;
    int x12;
    FmNamed(int v);
};

FmNamed::FmNamed(int v)
{
    x12 = v;
    vptr = (void *)0x082b836c;
}

__asm__(".global FUN_081810c0\n.set FUN_081810c0, _ZN7FmNamedC2Ei");
