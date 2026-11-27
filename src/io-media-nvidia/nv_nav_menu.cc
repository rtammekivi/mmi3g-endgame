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
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual int f16(int a, int b);
    virtual int f17();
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
    virtual int f17();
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
    virtual int f28();
    virtual int f29(int a);
    virtual int f30(int a, int b, int c);
    virtual void f31();
    virtual int f32(int a, int b);
    virtual int f33(int a, int b);
    virtual int f34(int a, int b);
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
int gn_resume(char *p) __asm__("FUN_082138e0");
int gn_pg_end2(char *p, int r) __asm__("FUN_08214a80");
void *gn_ctx_d00(void *p) __asm__("FUN_08202d00");
unsigned gn_pgc_count(void *p) __asm__("FUN_0826f2a0");

int gn_vm_85c0(void *v) __asm__("FUN_082085c0");
void gn_cfg_setstate(void *c, int s) __asm__("FUN_08205e20");
void gn_cfg_setmask(void *c, int m) __asm__("FUN_08206740");
int gn_sub_10c0(void *s) __asm__("FUN_082610c0");
int gn_sub_bc0(void *s) __asm__("FUN_08260bc0");
int gn_ctx_27e0(void *c, int a, int *n) __asm__("FUN_082027e0");
void gn_set_5d00(char *p, int a) __asm__("FUN_08215d00");

int gn_ctx_has_menu(void *c) __asm__("FUN_082011a0");
int gn_ctx_menu(void *c) __asm__("FUN_081ffb20");
int gn_ctx_has_menu2(void *c, int t) __asm__("FUN_082011c0");
int gn_ctx_menu_id(void *c, int t, int *a) __asm__("FUN_082013a0");
int gn_ctx_menu2(void *c, int a) __asm__("FUN_081ffb60");
int gn_cfg_6160(void *c, int a) __asm__("FUN_08206160");

int gn_ctx_has_title(void *c, int t) __asm__("FUN_08201200");
int gn_ctx_title_id(void *c, int t, int *a) __asm__("FUN_08201680");
bool gn_ctx_title_id_b(void *c, int t, int *a) __asm__("FUN_08201680");
int gn_ctx_title_menu(void *c, int a) __asm__("FUN_081ffe80");
int gn_ctx_ff2c0(void *c, int a) __asm__("FUN_081ff2c0");
void gn_sub_be0(void *s, int b) __asm__("FUN_08260be0");
int gn_sub_be0i(void *s, int b) __asm__("FUN_08260be0");
void gn_cfg_6160v(void *c, int a) __asm__("FUN_08206160");
int gn_ret_18e0(char *p, int c) __asm__("FUN_082118e0");
int gn_resume_chk(char *p, int a) __asm__("FUN_08214ce0");
int gn_title_menu_ext(char *p, int a) __asm__("FUN_082106c0");

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}

int gn_cmd_ff60(char *p) __asm__("FUN_0820ff60");
int gn_cmd_ff60(char *p)
{
    gn_stop(p);
    gn_vm_85c0(gn_f(p)->f8());
    gn_cfg_setstate(gn_f(p)->f10(), 1);
    gn_cfg_setmask(gn_f(p)->f10(), 0x10000);
    *(int *)(p + 88) = 0;
    return gn_f(p)->f16(0, 1);
}

int gn_still_10020(char *p) __asm__("FUN_08210020");
int gn_still_10020(char *p)
{
    return gn_vm_a8e0(gn_f(p)->f8());
}

int gn_still_10060(char *p) __asm__("FUN_08210060");
int gn_still_10060(char *p)
{
    return gn_vm_aa00(gn_f(p)->f8());
}

int gn_cmd_100a0(gn_Self *s, int a) __asm__("FUN_082100a0");
int gn_cmd_100a0(gn_Self *s, int a)
{
    return s->f34(gn_sub_10c0(gn_cfg_sub(gn_f((char *)s)->f10())), a);
}

int gn_still_10100(char *p, int a) __asm__("FUN_08210100");
int gn_still_10100(char *p, int a)
{
    return gn_vm_ab20(gn_f(p)->f8(), a);
}

int gn_cmd_10140(char *p, int a) __asm__("FUN_08210140");
int gn_cmd_10140(char *p, int a)
{
    gn_stop(p);
    int e = gn_pg_end2(p, a);
    if (e)
        return gn_err(p, e);
    return gn_seek_a80(p, 1);
}

int gn_cmd_101a0(char *p, int a) __asm__("FUN_082101a0");
int gn_cmd_101a0(char *p, int a)
{
    int n;
    int e = gn_check(p, gn_sub_bc0(gn_cfg_sub(gn_f(p)->f10())), a, &n);
    if (e)
        return gn_err(p, e);
    return gn_seek_ptt2(p, n);
}

int gn_cmd_10220(char *p, int a) __asm__("FUN_08210220");
int gn_cmd_10220(char *p, int a)
{
    gn_stop(p);
    return gn_seek_ptt2(p, a);
}

int gn_cmd_10260(char *p, int a) __asm__("FUN_08210260");
int gn_cmd_10260(char *p, int a)
{
    gn_stop(p);
    int e = gn_reset_c(p);
    if (e)
        return gn_err(p, e);
    gn_set_5d00(p, a);
    return gn_jump(p, a);
}

int gn_cmd_102e0(char *p, int a, int b) __asm__("FUN_082102e0");
int gn_cmd_102e0(char *p, int a, int b)
{
    int n;
    int e = gn_check(p, a, b, &n);
    if (e)
        return gn_err(p, e);
    return gn_seek_a80(p, n);
}

int gn_cmd_10340(gn_Self *s, int a, int b) __asm__("FUN_08210340");
int gn_cmd_10340(gn_Self *s, int a, int b)
{
    char *p = (char *)s;
    int n;
    gn_stop(p);
    int e = gn_ctx_27e0(gn_f(p)->f6(), a, &n);
    if (e)
        return gn_err(p, e);
    return s->f26(n, b);
}

int gn_cmd_103c0(gn_Self *s) __asm__("FUN_082103c0");
int gn_cmd_103c0(gn_Self *s)
{
    char *p = (char *)s;
    int e;
    gn_stop(p);
    if (*(int *)(p + 136) == 0) {
        e = gn_cfg_resume(gn_f(p)->f10(), 1);
        if (e)
            return gn_err(p, e);
        *(int *)(p + 136) = 1;
    }
    if (!gn_ctx_has_menu(gn_f(p)->f6()))
        return s->f17();
    e = gn_ctx_menu(gn_f(p)->f6());
    if (e)
        return gn_err(p, e);
    gn_cfg_setstate(gn_f(p)->f10(), 2);
    gn_cfg_setmask(gn_f(p)->f10(), 0x10000);
    *(int *)(p + 88) = e;
    gn_cfg_6160(gn_f(p)->f10(), 0);
    return gn_seek_a80(p, 1);
}

int gn_cmd_10540(char *p, int a) __asm__("FUN_08210540");
int gn_cmd_10540(char *p, int a)
{
    int e;
    if (a == 0) {
        if (!gn_ctx_has_menu2(gn_f(p)->f6(), 2))
            return gn_err(p, 0x80000048);
        gn_stop(p);
        e = gn_ctx_menu_id(gn_f(p)->f6(), 2, &a);
        if (e)
            return gn_err(p, e);
    }
    gn_stop(p);
    e = gn_ctx_menu2(gn_f(p)->f6(), a);
    if (e)
        return gn_err(p, e);
    gn_cfg_setstate(gn_f(p)->f10(), 3);
    gn_cfg_setmask(gn_f(p)->f10(), 0x10000);
    *(int *)(p + 88) = e;
    gn_cfg_6160(gn_f(p)->f10(), 0);
    return gn_seek_a80(p, 1);
}

int gn_cmd_106c0(char *p, int a) __asm__("FUN_082106c0");
int gn_cmd_106c0(char *p, int a)
{
    int e;
    if (a == 0) {
        if (!gn_ctx_has_title(gn_f(p)->f6(), 2))
            return 0x8000000a;
        gn_stop(p);
        e = gn_ctx_title_id(gn_f(p)->f6(), 2, &a);
        if (__builtin_expect(e, 0))
            return 0x8000000a;
    }
    gn_stop(p);
    e = gn_ctx_title_menu(gn_f(p)->f6(), a);
    if (e)
        return gn_err(p, e);
    gn_cfg_setstate(gn_f(p)->f10(), 6);
    gn_cfg_setmask(gn_f(p)->f10(), 0x10000);
    *(int *)(p + 88) = e;
    gn_cfg_6160(gn_f(p)->f10(), 0);
    return gn_seek_a80(p, 1);
}

int gn_cmd_10840(char *p, int a, int b, int c) __asm__("FUN_08210840");
int gn_cmd_10840(char *p, int a, int b, int c)
{
    if (a == 0) {
        if (b != 0)
            gn_sub_be0(gn_cfg_sub(gn_f(p)->f10()), b);
    } else {
        gn_stop(p);
        int e = gn_ctx_ff2c0(gn_f(p)->f6(), a);
        if (e)
            return gn_err(p, e);
        gn_sub_be0(gn_cfg_sub(gn_f(p)->f10()), b);
        gn_cfg_6160v(gn_f(p)->f10(), 0);
    }
    return gn_ret_18e0(p, c);
}

int gn_cmd_10960(gn_Self *s, int a) __asm__("FUN_08210960");
int gn_cmd_10960(gn_Self *s, int a)
{
    char *p = (char *)s;
    if (gn_cfg_state(gn_f(p)->f10()) == 5) {
        int e = gn_resume_chk(p, a);
        if (e)
            return gn_err(p, e);
    }
    return s->f28();
}

int gn_cmd_10a00(gn_Self *s, int a, int b) __asm__("FUN_08210a00");
int gn_cmd_10a00(gn_Self *s, int a, int b)
{
    char *p = (char *)s;
    if (gn_cfg_state(gn_f(p)->f10()) == 5) {
        int e = gn_resume_chk(p, b);
        if (e)
            return gn_err(p, e);
    }
    return s->f29(a);
}

int gn_cmd_10aa0(char *p, int a) __asm__("FUN_08210aa0");
int gn_cmd_10aa0(char *p, int a)
{
    return gn_title_menu_ext(p, a);
}

int gn_cmd_10ac0(gn_Self *s, int a, int b) __asm__("FUN_08210ac0");
int gn_cmd_10ac0(gn_Self *s, int a, int b)
{
    char *p = (char *)s;
    if (gn_cfg_state(gn_f(p)->f10()) == 5) {
        int e = gn_resume_chk(p, b);
        if (e)
            return gn_err(p, e);
    }
    return s->f30(0, 0, a);
}
