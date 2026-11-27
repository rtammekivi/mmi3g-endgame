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
int gn_seek_pg2(char *p, int n) __asm__("FUN_08211dc0");

void gn_stop2(char *p, int r) __asm__("FUN_08214bc0");
int gn_pg_aae0(void *s) __asm__("FUN_0826aae0");
int gn_pg_cnt(void *s) __asm__("FUN_0826a7a0");
int gn_pg_aa60(void *s) __asm__("FUN_0826aa60");
int gn_pg_aa80(void *s) __asm__("FUN_0826aa80");
int gn_pg_aaa0(void *s) __asm__("FUN_0826aaa0");
int gn_next_pg(char *p) __asm__("FUN_082136c0");
int gn_pg_end(char *p) __asm__("FUN_08214a80");
int gn_resume(char *p) __asm__("FUN_082138e0");
int gn_pg_end2(char *p, int r) __asm__("FUN_08214a80");
void *gn_ctx_d00(void *p) __asm__("FUN_08202d00");
unsigned gn_pgc_count(void *p) __asm__("FUN_0826f2a0");

int gn_vm_85c0(void *v) __asm__("FUN_082085c0");
void gn_cfg_setstate(void *c, int s) __asm__("FUN_08205e20");
void gn_cfg_setmask(void *c, int m) __asm__("FUN_08206740");
int gn_cfg_setmask_i(void *c, int m) __asm__("FUN_08206740");
int gn_cfg_setstate_i(void *c, int m) __asm__("FUN_08205e20");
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
int gn_resume_chk(char *p, int a) __asm__("FUN_08214ce0");
int gn_title_menu_ext(char *p, int a) __asm__("FUN_082106c0");

int gn_ctx_1240(void *c, int a) __asm__("FUN_08201240");
int gn_ctx_1960(void *c, int a, int *n) __asm__("FUN_08201960");
int gn_ctx_001c0(void *c, int n) __asm__("FUN_082001c0");
int gn_pg_aac0(void *s) __asm__("FUN_0826aac0");
int gn_ptt_72c0(void *q, int n) __asm__("FUN_082172c0");
void gn_ptt_7320(void *q, int n) __asm__("FUN_08217320");
int gn_ptt_7320i(void *q, int n) __asm__("FUN_08217320");
int gn_ptt_72c0i(void *q, int n) __asm__("FUN_082172c0");
int gn_ptt_7340(void *q) __asm__("FUN_08217340");
void *gn_pgc(char *p) __asm__("FUN_08214660");
int gn_pgc_chk(char *p, int n) __asm__("FUN_082142a0");
int gn_seek_5cc0(char *p) __asm__("FUN_08215cc0");
int gn_pg_a7e0(void *s, int n) __asm__("FUN_0826a7e0");
int gn_resume(char *p) __asm__("FUN_082138e0");

int gn_ctx_0e40(void *c, int a) __asm__("FUN_08200e40");
void *gn_ctx_2d80(void *c) __asm__("FUN_08202d80");
int gn_ctx_3740(void *c) __asm__("FUN_08203740");
int gn_c_da80(void *c) __asm__("FUN_0826da80");
void gn_cfg_6880(void *c, int f) __asm__("FUN_08206880");
int gn_dec_5f40(char *p, void *c, int s) __asm__("FUN_08215f40");
int gn_vm_8160(void *v, int a, int b, int c) __asm__("FUN_08208160");
int gn_pg_ad60(void *s, int n) __asm__("FUN_0826ad60");
int gn_find_2ce0(char *p, int n, void *c, int *a, int *b, int *d) __asm__("FUN_08212ce0");
int gn_play_2c00(char *p, int a, int b) __asm__("FUN_08212c00");
int gn_play_2c80(char *p) __asm__("FUN_08212c80");
int gn_stop_err(char *p, int e) __asm__("FUN_08211880");

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}
int gn_cmd_11520(char *p, int a) __asm__("FUN_08211520");
int gn_cmd_11520(char *p, int a)
{
    int e = gn_ctx_0e40(gn_f(p)->f6(), a);
    if (e < 0)
        return gn_stop_err(p, e);
    *(int *)(p + 84) = 1;
    if (*(int *)(p + 116))
        (*(int *)(p + 116))--;
    void *c = gn_ctx_2d80(gn_f(p)->f6());
    *(int *)(p + 104) = gn_ctx_3740(gn_f(p)->f6());
    int d = gn_c_da80(c);
    if (gn_pg_ade0(gn_pg(p), *(int *)(p + 104)) && gn_pg_ada0(gn_pg(p), *(int *)(p + 104)))
        gn_cfg_6880(gn_f(p)->f10(), 1);
    else if (!gn_pg_ade0(gn_pg(p), *(int *)(p + 108)) || gn_pg_ada0(gn_pg(p), *(int *)(p + 108)))
        gn_cfg_6880(gn_f(p)->f10(), 0);
    int r = gn_dec_5f40(p, c, gn_state(p));
    if (r) {
        e = gn_vm_8160(gn_f(p)->f8(), d + 1, d + r, 0);
        if (e)
            return gn_stop_err(p, e);
    }
    if (gn_state(p) != 0x10000 || !gn_pg_ad60(gn_pg(p), *(int *)(p + 104))) {
        int l0, l1, l2;
        if (!gn_find_2ce0(p, *(int *)(p + 104), c, &l2, &l0, &l1))
            return gn_play_2c80(p);
        *(int *)(p + 104) = l0;
        return gn_play_2c00(p, l2, l1);
    }
    return gn_play_2c80(p);
}

int gn_err(gn_Self *s, int e) __asm__("FUN_082117a0");
int gn_err(gn_Self *s, int e)
{
    switch (e) {
    case 0x8000000a:
    case 0x8000000b:
    case 0x80000028:
    case 0x8000002a:
    case 0x80000046:
    case 0x80000049:
    case 0x8000004b:
        if (gn_cfg_still(gn_f((char *)s)->f8()))
            s->f17();
        break;
    case 0x8000004d:
        break;
    }
    return e;
}

int gn_stop_err(char *p, int e)
{
    gn_stop(p);
    return gn_err((gn_Self *)p, e);
}

int gn_clr_118c0(char *p) __asm__("FUN_082118c0");
int gn_clr_118c0(char *p)
{
    *(int *)(p + 180) = 0;
    return 0;
}
