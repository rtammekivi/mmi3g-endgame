/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

extern char ps_cb_a_vt[] __asm__("d_082aec18");
extern char ps_cb_b_vt[] __asm__("d_082aebd8");

int ps_c060(char *p, int a, int b, int *c, void **d) __asm__("FUN_080ec060");
int ps_c160(char *p) __asm__("FUN_080ec160");
int ps_c180(char *p) __asm__("FUN_080ec180");
int ps_c1c0(char *p) __asm__("FUN_080ec1c0");
int ps_c200(char *p) __asm__("FUN_080ec200");
int ps_c220(char *p) __asm__("FUN_080ec220");
int ps_c260(char *p) __asm__("FUN_080ec260");
int ps_c280(char *p) __asm__("FUN_080ec280");

int t_080ed260(char *p, int a, int b, int *c, void **d) __asm__("FUN_080ed260");
int t_080ed260(char *p, int a, int b, int *c, void **d)
{
    return ps_c060(p - 128, a, b, c, d);
}

int t_080ed280(char *p) __asm__("FUN_080ed280");
int t_080ed280(char *p)
{
    return ps_c160(p - 128);
}

int t_080ed2a0(char *p) __asm__("FUN_080ed2a0");
int t_080ed2a0(char *p)
{
    return ps_c180(p - 128);
}

int t_080ed2c0(char *p) __asm__("FUN_080ed2c0");
int t_080ed2c0(char *p)
{
    return ps_c1c0(p - 128);
}

int t_080ed2e0(char *p) __asm__("FUN_080ed2e0");
int t_080ed2e0(char *p)
{
    return ps_c200(p - 128);
}

int t_080ed300(char *p) __asm__("FUN_080ed300");
int t_080ed300(char *p)
{
    return ps_c220(p - 128);
}

int t_080ed320(char *p) __asm__("FUN_080ed320");
int t_080ed320(char *p)
{
    return ps_c260(p - 128);
}

int t_080ed340(char *p) __asm__("FUN_080ed340");
int t_080ed340(char *p)
{
    return ps_c280(p - 128);
}

void ps_cb_a_dtor(void **p) __asm__("FUN_080ed360");
void ps_cb_a_dtor(void **p)
{
    *p = ps_cb_a_vt;
}

void ps_cb_a_ddtor(void **p) __asm__("FUN_080ed380");
void ps_cb_a_ddtor(void **p)
{
    *p = ps_cb_a_vt;
    _ZdlPv(p);
}

void ps_cb_b_dtor(void **p) __asm__("FUN_080ed3a0");
void ps_cb_b_dtor(void **p)
{
    *p = ps_cb_b_vt;
}

void ps_cb_b_ddtor(void **p) __asm__("FUN_080ed3c0");
void ps_cb_b_ddtor(void **p)
{
    *p = ps_cb_b_vt;
    _ZdlPv(p);
}

#define RET0(a) \
    int ps_##a(void *p) __asm__("FUN_" #a); \
    int ps_##a(void *p) { return 0; }

RET0(080ed3e0)
RET0(080ed400)
RET0(080ed420)
RET0(080ed440)
RET0(080ed460)
RET0(080ed480)
