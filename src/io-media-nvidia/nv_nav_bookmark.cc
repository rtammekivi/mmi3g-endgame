/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gn_If {
    virtual void f0();
    virtual void f1();
    virtual gn_If *f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void *f6();
    virtual void f7();
    virtual void *f8();
    virtual void f9();
    virtual void *f10();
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
    virtual int f16();
};

struct gn_Rsm {
    int v[9];
};

struct gn_Mark {
    int disc;
    unsigned dom : 3;
    unsigned title : 7;
    unsigned pgc : 15;
    unsigned char cell;
    unsigned button : 6;
    unsigned audio : 4;
    unsigned spu : 6;
    unsigned spu_on : 1;
    unsigned angle : 4;
    unsigned has_rsm : 1;
    gn_Rsm rsm;
    unsigned short gprm[16];
    unsigned short modes;
    int time;
};

int gn_cfg_state(void *p) __asm__("FUN_08205e00");
int gn_resume_chk(char *p, int a) __asm__("FUN_08214ce0");
int gn_title_cur(void *p) __asm__("FUN_08202de0");
int gn_pgc_cur(void *p) __asm__("FUN_08202e60");
int gn_cur_pg(char *p) __asm__("FUN_08215420");
int gn_button_get(void *s) __asm__("FUN_08260d00");
int gn_audio_get(void *s) __asm__("FUN_08260a40");
int gn_spu_get(void *s) __asm__("FUN_08260ac0");
int gn_spu_on(void *s) __asm__("FUN_08260b00");
int gn_angle_get(void *s) __asm__("FUN_08260b80");
unsigned short gn_gprm_get(void *s, int n) __asm__("FUN_08266fe0");
int gn_gprm_mode(void *s, int n) __asm__("FUN_08267060");
void *gn_ctx_angle(void *p) __asm__("FUN_08202d60");
int gn_dec_cur(void *p) __asm__("FUN_0826c640");
void *gn_cfg_sub(void *p) __asm__("FUN_08205ae0");
void *gn_cfg_gprm(void *p) __asm__("FUN_08205b20");
int gn_disc_id(void *p) __asm__("FUN_08204480");
void gn_stop(char *p) __asm__("FUN_08214bc0");
void gn_button_set(void *s, int n) __asm__("FUN_08260ca0");
void gn_audio_set(void *s, int n) __asm__("FUN_08260a20");
void gn_spu_set(void *s, int n, int on) __asm__("FUN_08260a60");
void gn_angle_set(void *s, int n) __asm__("FUN_08260b20");
void gn_gprm_set(void *s, int n, int mode, int v) __asm__("FUN_08267080");
int gn_err(char *p, int e) __asm__("FUN_082117a0");
int gn_clr_118c0(char *p) __asm__("FUN_082118c0");
int gn_open(char *p, int dom, int title, int pgc, int cell, int time) __asm__("FUN_082159c0");

static inline gn_If *gn_f(char *p)
{
    return ((gn_If *)(p + 8))->f2();
}

int gn_mark_save(char *p, gn_Mark *m) __asm__("FUN_0820caa0");
int gn_mark_save(char *p, gn_Mark *m)
{
    m->dom = 0;
    switch (gn_cfg_state(gn_f(p)->f10())) {
    case 5: {
        int r = gn_resume_chk(p, 0);
        if (r)
            return gn_err(p, r);
        m->dom = 5;
        m->rsm = *(gn_Rsm *)(p + 184);
        m->has_rsm = 1;
        break;
    }
    case 1:
        if (!*(int *)(p + 180))
            return gn_err(p, 0x8000002a);
        m->dom = 5;
        m->rsm = *(gn_Rsm *)(p + 184);
        m->has_rsm = 1;
        break;
    case 3:
    case 4:
        m->dom = gn_cfg_state(gn_f(p)->f10());
        if (*(int *)(p + 180)) {
            m->rsm = *(gn_Rsm *)(p + 184);
            m->has_rsm = 1;
        } else {
            m->has_rsm = 0;
        }
        break;
    default:
        return gn_err(p, 0x8000002a);
    }
    m->disc = gn_disc_id(gn_f(p)->f6());
    m->title = gn_title_cur(gn_f(p)->f6());
    m->pgc = gn_pgc_cur(gn_f(p)->f6());
    m->cell = gn_cur_pg(p);
    m->button = gn_button_get(gn_cfg_sub(gn_f(p)->f10()));
    m->audio = gn_audio_get(gn_cfg_sub(gn_f(p)->f10()));
    m->spu = gn_spu_get(gn_cfg_sub(gn_f(p)->f10()));
    m->spu_on = gn_spu_on(gn_cfg_sub(gn_f(p)->f10()));
    m->angle = gn_angle_get(gn_cfg_sub(gn_f(p)->f10()));
    m->modes = 0;
    for (unsigned i = 0; i < 16; i++) {
        m->gprm[i] = gn_gprm_get(gn_cfg_gprm(gn_f(p)->f10()), i);
        if (gn_gprm_mode(gn_cfg_gprm(gn_f(p)->f10()), i) == 1)
            m->modes |= 1 << i;
    }
    if (!*(int *)(p + 68))
        m->time = gn_dec_cur(gn_ctx_angle(gn_f(p)->f6()));
    else
        m->time = 0;
    return 0;
}

int gn_mark_restore(gn_Self *s, gn_Mark *m) __asm__("FUN_0820cf00");
int gn_mark_restore(gn_Self *s, gn_Mark *m)
{
    char *p = (char *)s;
    if (m->disc != gn_disc_id(gn_f(p)->f6()))
        return gn_err(p, 0x80000047);
    switch (m->dom) {
    case 1:
    case 5:
        if (!m->has_rsm)
            return gn_err(p, 0x80000047);
        break;
    case 3:
    case 4:
        break;
    default:
        return gn_err(p, 0x80000047);
    }
    gn_stop(p);
    gn_button_set(gn_cfg_sub(gn_f(p)->f10()), m->button);
    gn_audio_set(gn_cfg_sub(gn_f(p)->f10()), m->audio);
    gn_spu_set(gn_cfg_sub(gn_f(p)->f10()), m->spu, m->spu_on);
    gn_angle_set(gn_cfg_sub(gn_f(p)->f10()), m->angle);
    if (m->has_rsm) {
        *(gn_Rsm *)(p + 184) = m->rsm;
        *(int *)(p + 180) = 1;
    } else {
        gn_clr_118c0(p);
    }
    for (unsigned i = 0; i < 16; i++) {
        int mode = 0;
        if ((m->modes >> i) & 1)
            mode = 1;
        gn_gprm_set(gn_cfg_gprm(gn_f(p)->f10()), i, mode, m->gprm[i]);
    }
    switch (m->dom) {
    case 1:
    case 5:
        return s->f16();
    case 3:
    case 4:
        return gn_open(p, m->dom, m->title, m->pgc, m->cell, m->time);
    }
    return gn_err(p, 0x80000047);
}
