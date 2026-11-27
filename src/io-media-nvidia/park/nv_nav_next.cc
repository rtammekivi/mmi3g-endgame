/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gn_If {
    virtual void f0();
    virtual void f1();
    virtual gn_If *f2();
    virtual gn_If *f3();
    virtual void f4();
    virtual void f5();
    virtual void *f6();
    virtual void f7();
    virtual void *f8();
    virtual void f9();
    virtual void *f10();
    virtual int f11(int a);
};

struct gn_Self {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual int f13();
    virtual void f14();
    virtual void f15();
    virtual int f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual int f23();
    virtual void f24();
    virtual void f25();
    virtual int f26(int a, int b);
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual int f32(int a, int b);
    virtual int f33(int a, int b);
};

void *gn_cfg_sub(void *p) __asm__("FUN_08205ae0");
int gn_cfg_state(void *p) __asm__("FUN_08205e00");
void gn_angle_set(void *s, int n) __asm__("FUN_08260b20");
int gn_cfg_still(void *p) __asm__("FUN_08208ba0");
unsigned gn_angle_count(void *p, int n) __asm__("FUN_08203200");
void *gn_ctx_angle(void *p) __asm__("FUN_08202d60");
int gn_angle_find(void *p, int a, int *out) __asm__("FUN_0826c6a0");
void *gn_pg(char *p) __asm__("FUN_082145e0");
int gn_pg_ade0(void *s, int n) __asm__("FUN_0826ade0");
int gn_pg_ada0(void *s, int n) __asm__("FUN_0826ada0");
int gn_pg_angle(void *s, int n, int a) __asm__("FUN_0826b120");
void gn_stop(char *p) __asm__("FUN_08214bc0");
int gn_err(char *p, int e) __asm__("FUN_082117a0");
int gn_jump(char *p, int n) __asm__("FUN_08212420");
int gn_jump_cell(char *p, int n) __asm__("FUN_08212760");
int gn_cfg_check(void *p, int a) __asm__("FUN_08205ca0");
int gn_cfg_mode(void *p) __asm__("FUN_08205d20");
int gn_reset_a(char *p) __asm__("FUN_08213ac0");
int gn_reset_b(char *p) __asm__("FUN_08213f40");
int gn_spu_cur(void *s) __asm__("FUN_08260ac0");
void *gn_dec_cur(void *p) __asm__("FUN_0826c640");
int gn_ctx_cell(void *p, void *d, int s) __asm__("FUN_082037c0");
int gn_pg_cell(void *s, int n) __asm__("FUN_0826acc0");
void *gn_ctx_dec(void *p) __asm__("FUN_08202dc0");
int gn_dec_e960(void *d, int a) __asm__("FUN_0826d320");
int gn_dec_find(void *d, int a, int b, int c, int e) __asm__("FUN_0826cce0");
int gn_play_at(char *p, int r, int f) __asm__("FUN_082146a0");
int gn_play_at2(char *p, int r, int f) __asm__("FUN_08214860");
int gn_state(char *p) __asm__("FUN_08215f00");
int gn_cfg_resume(void *p, int f) __asm__("FUN_082060a0");
int gn_ctx_has(void *p, int a, int b) __asm__("FUN_08201280");
int gn_check(char *p, int a, int f, int *n) __asm__("FUN_08215440");
int gn_ctx_title(void *p, int a) __asm__("FUN_08201320");
int gn_pg_abc0(void *s) __asm__("FUN_0826abc0");
int gn_reset_c(char *p) __asm__("FUN_08213a00");
int gn_title(char *p, int a) __asm__("FUN_08212b20");
int gn_df40(gn_Self *p, int s) __asm__("FUN_0820df40");
void gn_sub_d80(void *s, int a) __asm__("FUN_08260d80");
int gn_vm_aa00(void *v) __asm__("FUN_0820aa00");
int gn_vm_a8e0(void *v) __asm__("FUN_0820a8e0");
int gn_vm_ab20(void *v, int f) __asm__("FUN_0820ab20");
int gn_stop_play(char *p, int a, int b) __asm__("FUN_08210aa0");
int gn_cur_pg(char *p) __asm__("FUN_08215420");
int gn_sub_b80(void *s) __asm__("FUN_08260b80");
int gn_pg_aee0(void *s, int x, int a, int *n) __asm__("FUN_0826aee0");
int gn_pg_af80(void *s, int x, int a, int *n) __asm__("FUN_0826af80");
int gn_pg_ptt(void *s, int x) __asm__("FUN_0826b040");
int gn_seek_pg(char *p, int n) __asm__("FUN_08211dc0");

void gn_stop2(char *p, int r) __asm__("FUN_08214bc0");
int gn_pg_aae0(void *s) __asm__("FUN_0826aae0");
int gn_pg_cnt(void *s) __asm__("FUN_0826a7a0");
int gn_pg_aa60(void *s) __asm__("FUN_0826aa60");
int gn_pg_aa80(void *s) __asm__("FUN_0826aa80");
int gn_pg_aaa0(void *s) __asm__("FUN_0826aaa0");
int gn_next_pg(char *p) __asm__("FUN_082136c0");
int gn_seek_ptt2(char *p, int n) __asm__("FUN_08211ae0");
int gn_seek_a80(char *p, int n) __asm__("FUN_08211a80");
int gn_pg_end(char *p) __asm__("FUN_08214a80");
int gn_pg_end2(char *p, int r) __asm__("FUN_08214a80");
void *gn_ctx_d00(void *p) __asm__("FUN_08202d00");
unsigned gn_pgc_count(void *p) __asm__("FUN_0826f2a0");

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}

int gn_cmd_f5c0(char *p) __asm__("FUN_0820f5c0");
int gn_cmd_f5c0(char *p)
{
    int st = gn_cfg_state(gn_f(p)->f10());
    if (st == 7) {
        void *d = gn_ctx_d00(gn_f(p)->f6());
        if (*(unsigned *)(p + 124) < gn_pgc_count(d)) {
            gn_stop(p);
            gn_seek_pg(p, *(unsigned *)(p + 124) + 1);
        }
        return 0;
    }
    if (st == 6)
        return 0;
    int x = gn_cur_pg(p);
    unsigned ptt = gn_pg_ptt(gn_pg(p), x);
    if (gn_pg_aae0(gn_pg(p))) {
        {
            int *m = (int *)(p + 64);
            if (m[12] == 0)
                goto check;
        }
    next:
        gn_stop(p);
        return gn_next_pg(p);
    }
    {
        unsigned n = ptt + 1;
        if (!gn_pg_cnt(gn_pg(p)))
            return 0;
        if (n <= gn_pg_cnt(gn_pg(p))) {
            gn_stop(p);
            return gn_seek_ptt2(p, n);
        }
    }
check:
    if (gn_pg_aa60(gn_pg(p)))
        goto next;
    return gn_err(p, 0x80000030);
}
int gn_cmd_f7c0(gn_Self *s) __asm__("FUN_0820f7c0");
int gn_cmd_f7c0(gn_Self *s)
{
    char *p = (char *)s;
    int st = gn_cfg_state(gn_f(p)->f10());
    if (st == 7) {
        if (*(unsigned *)(p + 124) > 1) {
            gn_stop(p);
            gn_seek_pg(p, *(unsigned *)(p + 124) - 1);
        }
        return 0;
    }
    if (st == 6)
        return 0;
    int x = gn_cur_pg(p);
    int ptt = gn_pg_ptt(gn_pg(p), x);
    if (gn_pg_aae0(gn_pg(p)))
        goto alt;
    if (--ptt == 0)
        goto alt;
    gn_stop(p);
    return gn_seek_ptt2(p, ptt);
alt:
    if (!gn_pg_aa80(gn_pg(p))) {
        gn_stop(p);
        return gn_seek_ptt2(p, 1);
    }
    return s->f13();
}
