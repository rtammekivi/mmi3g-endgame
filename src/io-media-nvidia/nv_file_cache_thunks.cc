/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct hc_Obj {
    void *vt;
};

#define hc_adj(p, off) ((hc_Obj *)((char *)(p) + *(int *)((char *)(p)->vt + (off))))

int hc_release(hc_Obj *p) __asm__("hc_release_aea0");
__asm__(".set hc_release_aea0, FUN_0824aea4 - 4");

int hc_f_46de0(hc_Obj *p, int a, int b, int c) __asm__("FUN_08246de0");
int hc_f_471e0(hc_Obj *p, int a, int b, int c) __asm__("FUN_082471e0");
int hc_f_476c0(hc_Obj *p, int a, int b, int c) __asm__("FUN_082476c0");
int hc_f_478c0(hc_Obj *p, int a, int b, int c) __asm__("FUN_082478c0");
int hc_f_47bc0(hc_Obj *p, int a, int b, int c) __asm__("FUN_08247bc0");
int hc_f_47e00(hc_Obj *p, int a, int b, int c) __asm__("FUN_08247e00");
int hc_f_48040(hc_Obj *p, int a, int b, int c, int d) __asm__("FUN_08248040");
int hc_f_484a0(hc_Obj *p, int a, int b, int c, int d) __asm__("FUN_082484a0");

int hc_release_thunk(hc_Obj *p) __asm__("hc_release_thunk");
int hc_release_thunk(hc_Obj *p)
{
    return hc_release(hc_adj(p, -16));
}

int hc_t_46de0(hc_Obj *p, int a, int b, int c)
{
    return hc_f_46de0(hc_adj(p, -20), a, b, c);
}

int hc_t_471e0(hc_Obj *p, int a, int b, int c)
{
    return hc_f_471e0(hc_adj(p, -20), a, b, c);
}

int hc_t_476c0(hc_Obj *p, int a, int b, int c)
{
    return hc_f_476c0(hc_adj(p, -24), a, b, c);
}

int hc_t_478c0(hc_Obj *p, int a, int b, int c)
{
    return hc_f_478c0(hc_adj(p, -28), a, b, c);
}

int hc_t_47bc0(hc_Obj *p, int a, int b, int c)
{
    return hc_f_47bc0(hc_adj(p, -32), a, b, c);
}

int hc_t_47e00(hc_Obj *p, int a, int b, int c)
{
    return hc_f_47e00(hc_adj(p, -36), a, b, c);
}

int hc_t_48040(hc_Obj *p, int a, int b, int c, int d) __asm__("FUN_0824afc0");
int hc_t_48040(hc_Obj *p, int a, int b, int c, int d)
{
    return hc_f_48040(hc_adj(p, -44), a, b, c, d);
}

int hc_t_484a0(hc_Obj *p, int a, int b, int c, int d) __asm__("FUN_0824b000");
int hc_t_484a0(hc_Obj *p, int a, int b, int c, int d)
{
    return hc_f_484a0(hc_adj(p, -100), a, b, c, d);
}
