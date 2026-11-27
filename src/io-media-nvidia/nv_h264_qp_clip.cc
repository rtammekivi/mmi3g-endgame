/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_ref {
    int a;
    int b;
};

struct gd_reflists {
    int x0;
    int x4;
    gd_ref ref[2][33];
};

int gd_qp_clip(void *self, int qp, int off) __asm__("FUN_081e5ae0");
void gd_ref_get(gd_reflists *l, int list, int idx, int *a, int *b) __asm__("FUN_081e5b20");

int gd_qp_clip(void *self, int qp, int off)
{
    int t = qp + off;
    int q = 0;
    if (t >= 0) {
        q = t;
        if (q > 51)
            q = 51;
    }
    if (q > 29)
        return ((const int *)0x0837988c)[q];
    return q;
}

void gd_ref_get(gd_reflists *l, int list, int idx, int *a, int *b)
{
    *a = l->ref[list][idx].a;
    *b = l->ref[list][idx].b;
}
