/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct gj_Ctx;

struct gj_If {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual gj_If *f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void *f11();
};

int gj_cfg_state(void *p) __asm__("FUN_08205e00");
void *gj_ctx_02d20(char *p) __asm__("FUN_08202d20");
void *gj_cfg_sub_c(void *p) __asm__("FUN_08205b00");
unsigned gj_sub_cur(void *s) __asm__("FUN_08260bc0");
int gj_trk_open(void *s) __asm__("FUN_082678c0");
int gj_pg_valid(void *s, int n) __asm__("FUN_0826a8e0");
int gj_pg_get(void *s, int n) __asm__("FUN_0826a920");
int gj_ctx_first(char *p) __asm__("FUN_082044a0");

int gj_ctx_4e0(char *p, int *a, int *out) __asm__("FUN_082034e0");
int gj_ctx_4e0(char *p, int *a, int *out)
{
    int s = gj_cfg_state(((gj_If *)p)->f3()->f11());
    int v = 0;
    if (__builtin_expect(s == 5, 0)) {
        v = *a;
        if (__builtin_expect(v == 15 || !gj_pg_valid(gj_ctx_02d20(p), v), 0)) {
            *a = gj_ctx_first(p);
        }
        v = *a;
    }
    if (v == 15)
        return 0;
    void *x = gj_ctx_02d20(p);
    if (!gj_pg_valid(x, v))
        return 0;
    *out = gj_pg_get(x, v);
    return 1;
}
