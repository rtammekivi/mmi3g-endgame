/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSub;
struct NvSubVt {
    void *v[2];
    int (*f2)(NvSub *s);
};
struct NvSub {
    NvSubVt *vt;
    int F2() { return vt->f2(this); }
};

struct NvMedia {
    char pad[0x1198];
    NvSub *sub;
};

int media_sub_f2(NvMedia *m) __asm__("FUN_080d0700");
int media_sub_f2(NvMedia *m)
{
    return m->sub->F2();
}

int t_08187520(char *p, int a, int b, int c) __asm__("FUN_08187520");
int t_08187660(char *p, int a, int b, int c) __asm__("FUN_08187660");
int t_081877a0(char *p, int a, int b, int c) __asm__("FUN_081877a0");

int th_080d0720(char *p, int a, int b, int c) __asm__("FUN_080d0720");
int th_080d0720(char *p, int a, int b, int c)
{
    return t_08187520(p + 12, a, b, c);
}

int th_080d0740(char *p, int a, int b, int c) __asm__("FUN_080d0740");
int th_080d0740(char *p, int a, int b, int c)
{
    return t_08187660(p + 12, a, b, c);
}

int th_080d0760(char *p, int a, int b, int c) __asm__("FUN_080d0760");
int th_080d0760(char *p, int a, int b, int c)
{
    return t_081877a0(p + 12, a, b, c);
}
