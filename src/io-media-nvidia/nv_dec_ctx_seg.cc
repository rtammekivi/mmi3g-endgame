/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gj_If {
    virtual void f0();
    virtual void f1();
    virtual gj_If *f2();
    virtual gj_If *f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual int f8();
    virtual void f9();
    virtual void *f10();
    virtual void *f11();
};

int gj_cfg_state(void *p) __asm__("FUN_08205e00");
void *gj_cfg_sub(void *p) __asm__("FUN_08205ae0");
void *gj_ctx_02d20(char *p) __asm__("FUN_08202d20");
int gj_ctx_02de0(char *p) __asm__("FUN_08202de0");
int gj_pg_valid2(void *s, int n) __asm__("FUN_0826a900");
int gj_pg_get2(void *s, int n) __asm__("FUN_0826a940");
int gj_ctx_alt1(char *p) __asm__("FUN_08204aa0");
int gj_ctx_alt2(char *p) __asm__("FUN_082050a0");
int gj_pg_play(void *s, unsigned a, unsigned b, int c) __asm__("FUN_0826ae20");
int gj_attr_set(int a, int b, int c, int d, int *e) __asm__("FUN_08207440");
bool gj_ctx_check(char *p, int *q) __asm__("FUN_08200d00");
bool gj_ctx_apply(char *p, int *q) __asm__("FUN_08200f80");
bool gj_tm_valid(void *s) __asm__("FUN_0826dac0");
int gj_tm_get(void *s, int n) __asm__("FUN_0826db80");
bool gj_tm_has(void *s, int n) __asm__("FUN_0826dc60");
int gj_tm_off(void *s, int n) __asm__("FUN_0826dc80");
int gj_sub_cur2(void *s) __asm__("FUN_08260e60");
int gj_seg_time(void *s, int b, int v) __asm__("FUN_08269e00");

int gj_ctx_600(char *p, int *a, int *out) __asm__("FUN_08203600");

int gj_ctx_920(char *p, int b) __asm__("FUN_08203920");
int gj_ctx_920(char *p, int b)
{
    if (!*(int *)(p + 40))
        return 0xffff;
    int v = gj_sub_cur2(gj_cfg_sub(((gj_If *)p)->f2()->f10()));
    if (v == 15)
        return 0xffff;
    return gj_seg_time(p + 0x514, b, v);
}
