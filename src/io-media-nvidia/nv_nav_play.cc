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
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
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

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}

int gn_play_e960(char *p, int a) __asm__("FUN_0820e960");
int gn_play_e960(char *p, int a)
{
    return gn_play_at(p, gn_dec_e960(gn_ctx_dec(gn_f(p)->f6()), a), 1);
}

int gn_play_e9c0(char *p, int a, int b, int c, int d) __asm__("FUN_0820e9c0");
int gn_play_e9c0(char *p, int a, int b, int c, int d)
{
    int r = gn_dec_find(gn_ctx_dec(gn_f(p)->f6()), a, b, c, d);
    if (r == 0)
        return gn_err(p, 0x80000035);
    return gn_play_at(p, r, 0);
}

int gn_play_ea80(char *p, int a, int b, int c, int d) __asm__("FUN_0820ea80");
int gn_play_ea80(char *p, int a, int b, int c, int d)
{
    if (gn_state(p) != 0x10000)
        return gn_err(p, 0x8000002c);
    int r = gn_dec_find(gn_ctx_dec(gn_f(p)->f6()), a, b, c, d);
    if (r == 0)
        return 0;
    return gn_play_at2(p, r, 0);
}

int gn_cmd_eb60(gn_Self *p, int a) __asm__("FUN_0820eb60");
int gn_cmd_eb60(gn_Self *p, int a)
{
    gn_stop((char *)p);
    int e = gn_cfg_resume(gn_f((char *)p)->f10(), 1);
    if (e)
        return gn_err((char *)p, e);
    return p->f26(a, 1);
}

int gn_cmd_ec00(gn_Self *p, int a, int b) __asm__("FUN_0820ec00");
int gn_cmd_ec00(gn_Self *p, int a, int b)
{
    if (!gn_ctx_has(gn_f((char *)p)->f6(), a, b))
        return 1;
    gn_stop((char *)p);
    int e = gn_cfg_resume(gn_f((char *)p)->f10(), 1);
    if (e)
        return gn_err((char *)p, e);
    return p->f26(a, b);
}

int gn_cmd_ece0(char *p, int a, int b) __asm__("FUN_0820ece0");
int gn_cmd_ece0(char *p, int a, int b)
{
    int n;
    int e = gn_check(p, a, 1, &n);
    if (e)
        return gn_err(p, e);
    if (!gn_ctx_title(gn_f(p)->f6(), b))
        return gn_err(p, 0x80000033);
    e = gn_cfg_resume(gn_f(p)->f10(), 1);
    if (e)
        return gn_err(p, e);
    e = gn_pg_abc0(gn_pg(p));
    if (e)
        return gn_err(p, e);
    e = gn_reset_c(p);
    if (e)
        return gn_err(p, e);
    return gn_title(p, b);
}

int gn_cmd_ede0(char *p, int a) __asm__("FUN_0820ede0");
int gn_cmd_ede0(char *p, int a)
{
    if (!gn_ctx_title(gn_f(p)->f6(), a))
        return gn_err(p, 0x80000033);
    gn_stop(p);
    return gn_title(p, a);
}

int gn_cmd_ee60(gn_Self *p) __asm__("FUN_0820ee60");
int gn_cmd_ee60(gn_Self *p)
{
    return p->f23();
}

int gn_cmd_ee80(gn_Self *p, int a) __asm__("FUN_0820ee80");
int gn_cmd_ee80(gn_Self *p, int a)
{
    if (gn_cfg_mode(gn_f((char *)p)->f10()) == 4)
        gn_df40(p, gn_state((char *)p));
    if (gn_cfg_state(gn_f((char *)p)->f10()) == 1) {
        int e = gn_cfg_resume(gn_f((char *)p)->f10(), 1);
        if (e)
            return gn_err((char *)p, e);
    }
    if (a == 2)
        return p->f32(0, 0);
    return p->f33(a, 0);
}

int gn_cmd_efa0(char *p, int a) __asm__("FUN_0820efa0");
int gn_cmd_efa0(char *p, int a)
{
    gn_sub_d80(gn_cfg_sub(gn_f(p)->f10()), a);
    return gn_f(p)->f3()->f11(a);
}

int gn_nimpl_f020() __asm__("FUN_0820f020");
int gn_nimpl_f020()
{
    return 0x8000000c;
}

int gn_nimpl_f040() __asm__("FUN_0820f040");
int gn_nimpl_f040()
{
    return 0x8000000c;
}

int gn_nimpl_f060() __asm__("FUN_0820f060");
int gn_nimpl_f060()
{
    return 0x8000000c;
}

int gn_nimpl_f080() __asm__("FUN_0820f080");
int gn_nimpl_f080()
{
    return 0x8000000c;
}

int gn_nimpl_f0a0() __asm__("FUN_0820f0a0");
int gn_nimpl_f0a0()
{
    return 0x8000000c;
}

int gn_nimpl_f0c0() __asm__("FUN_0820f0c0");
int gn_nimpl_f0c0()
{
    return 0x8000000c;
}

int gn_nimpl_f0e0() __asm__("FUN_0820f0e0");
int gn_nimpl_f0e0()
{
    return 0x8000000c;
}

int gn_nimpl_f100() __asm__("FUN_0820f100");
int gn_nimpl_f100()
{
    return 0x8000000c;
}

int gn_still_f120(char *p) __asm__("FUN_0820f120");
int gn_still_f120(char *p)
{
    return gn_vm_aa00(gn_f(p)->f8());
}

int gn_still_f160(char *p) __asm__("FUN_0820f160");
int gn_still_f160(char *p)
{
    return gn_vm_a8e0(gn_f(p)->f8());
}

int gn_still_f1a0(char *p) __asm__("FUN_0820f1a0");
int gn_still_f1a0(char *p)
{
    return gn_vm_ab20(gn_f(p)->f8(), 1);
}

int gn_cmd_f1e0(char *p) __asm__("FUN_0820f1e0");
int gn_cmd_f1e0(char *p)
{
    if (gn_cfg_state(gn_f(p)->f10()) == 1) {
        int e = gn_cfg_resume(gn_f(p)->f10(), 1);
        if (e)
            return gn_err(p, e);
    }
    return gn_stop_play(p, 0, 0);
}

int gn_nimpl_f280() __asm__("FUN_0820f280");
int gn_nimpl_f280()
{
    return 0x8000000c;
}

int gn_nimpl_f2a0() __asm__("FUN_0820f2a0");
int gn_nimpl_f2a0()
{
    return 0x8000000c;
}

int gn_nimpl_f2c0() __asm__("FUN_0820f2c0");
int gn_nimpl_f2c0()
{
    return 0x8000000c;
}

int gn_cmd_f2e0(char *p) __asm__("FUN_0820f2e0");
int gn_cmd_f2e0(char *p)
{
    gn_stop(p);
    return gn_jump(p, gn_cur_pg(p));
}

int gn_cmd_f320(char *p) __asm__("FUN_0820f320");
int gn_cmd_f320(char *p)
{
    int x = gn_cur_pg(p);
    int s = gn_sub_b80(gn_cfg_sub(gn_f(p)->f10()));
    int n;
    if (gn_pg_aee0(gn_pg(p), x, s, &n) && gn_pg_ptt(gn_pg(p), x) == gn_pg_ptt(gn_pg(p), n)) {
        gn_stop(p);
        return gn_jump(p, n);
    }
    return gn_err(p, 0x80000044);
}

int gn_cmd_f400(char *p) __asm__("FUN_0820f400");
int gn_cmd_f400(char *p)
{
    int x = gn_cur_pg(p);
    int s = gn_sub_b80(gn_cfg_sub(gn_f(p)->f10()));
    int n;
    if (gn_pg_af80(gn_pg(p), x, s, &n) && gn_pg_ptt(gn_pg(p), x) == gn_pg_ptt(gn_pg(p), n)) {
        gn_stop(p);
        return gn_jump(p, n);
    }
    return gn_err(p, 0x80000044);
}
