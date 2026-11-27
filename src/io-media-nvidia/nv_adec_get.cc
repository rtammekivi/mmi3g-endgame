/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3=0x08045630 */
struct nv_adec_dsp {
    char pad0[12];
    int caps;
    char pad10[4];
    int h;
    void *ext;
    int cfg;
    void *dsp;
};

struct nv_amode {
    int mode;
    int mode2;
    int x8;
    int xc;
};

struct nv_adec {
    void *vt;
    char pad4[0xb8];
    nv_adec_dsp d;
    char cfg[0x5c];
    char info[0x20];
    nv_amode m;
    char pad16c[8];
    char x174[0x558];
    char x6cc[0x58];
    char x724[0x10];
};

int nv_adec_get_info(nv_adec *a, void *b) __asm__("FUN_080dfc20");
int nv_adec_put_data(nv_adec *a, void *b) __asm__("FUN_080dfd60");

int nv_adec_set_mode(nv_adec *a, nv_amode *m) __asm__("FUN_080dfa00");
int nv_adec_set_mode(nv_adec *a, nv_amode *m)
{
    a->m = *m;
    return 0;
}

nv_adec *nv_adec_self(nv_adec *a) __asm__("FUN_080dfa20");
nv_adec *nv_adec_self(nv_adec *a)
{
    return a;
}

void *nv_adec_x16c(nv_adec *a) __asm__("FUN_080dfa40");
void *nv_adec_x16c(nv_adec *a)
{
    return a->pad16c;
}

void *nv_adec_x174(nv_adec *a) __asm__("FUN_080dfa60");
void *nv_adec_x174(nv_adec *a)
{
    return a->x174;
}

void *nv_adec_x6cc(nv_adec *a) __asm__("FUN_080dfa80");
void *nv_adec_x6cc(nv_adec *a)
{
    return a->x6cc;
}

void *nv_adec_x724(nv_adec *a) __asm__("FUN_080dfaa0");
void *nv_adec_x724(nv_adec *a)
{
    return a->x724;
}

void *nv_adec_cfg(nv_adec *a) __asm__("FUN_080dfac0");
void *nv_adec_cfg(nv_adec *a)
{
    return a->cfg;
}

nv_amode *nv_adec_mode(nv_adec *a) __asm__("FUN_080dfae0");
nv_amode *nv_adec_mode(nv_adec *a)
{
    return &a->m;
}

void *nv_adec_dsp_obj(nv_adec *a) __asm__("FUN_080dfb00");
void *nv_adec_dsp_obj(nv_adec *a)
{
    return a->d.dsp;
}

int nv_adec_dsp_handle(nv_adec *a) __asm__("FUN_080dfb20");
int nv_adec_dsp_handle(nv_adec *a)
{
    return a->d.h;
}

int nv_adec_dsp_cfg(nv_adec *a) __asm__("FUN_080dfb40");
int nv_adec_dsp_cfg(nv_adec *a)
{
    return a->d.cfg;
}

void *nv_adec_dsp_ext(nv_adec *a) __asm__("FUN_080dfb60");
void *nv_adec_dsp_ext(nv_adec *a)
{
    return a->d.ext;
}

long long nv_adec_to_ticks(nv_adec *a, long long t) __asm__("FUN_080dfb80");
long long nv_adec_to_ticks(nv_adec *a, long long t)
{
    return t * 1000 / 9;
}

int nv_adec_ret0(nv_adec *a) __asm__("FUN_080dfbc0");
int nv_adec_ret0(nv_adec *a)
{
    return 0;
}

int nv_adec_get_info_th(nv_adec *a, void *b) __asm__("FUN_080dfbe0");
int nv_adec_get_info_th(nv_adec *a, void *b)
{
    return nv_adec_get_info(a, b);
}

int nv_adec_put_data_th(nv_adec *a, void *b) __asm__("FUN_080dfc00");
int nv_adec_put_data_th(nv_adec *a, void *b)
{
    return nv_adec_put_data(a, b);
}
