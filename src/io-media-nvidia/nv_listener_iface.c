/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct msg32 {
    int type;
    int arg;
    int pad[6];
};

void msg_post(void *p, struct msg32 *m) __asm__("FUN_080b3220");
void op_delete(void *p) __asm__("_ZdlPv");
int t_80b1c80(char *p) __asm__("FUN_080b1c80");
int t_80b20a0(char *p) __asm__("FUN_080b20a0");
int t_80b2cc0(char *p) __asm__("FUN_080b2cc0");
int t_80b2d00(char *p) __asm__("FUN_080b2d00");
int t_80b2d20(char *p) __asm__("FUN_080b2d20");

void nop_4360(void) __asm__("FUN_080b4360");
void nop_4380(void) __asm__("FUN_080b4380");
void post_10(void *p, int a) __asm__("FUN_080b43a0");
void post_11(void *p, int a) __asm__("FUN_080b43c0");
void post_14(void *p, int a) __asm__("FUN_080b43e0");
void post_12(void *p) __asm__("FUN_080b4400");
void post_13(void *p) __asm__("FUN_080b4420");
int ret0_4440(void) __asm__("FUN_080b4440");
int ret0_4460(void) __asm__("FUN_080b4460");
int ret0_4480(void) __asm__("FUN_080b4480");
int ret0_44a0(void) __asm__("FUN_080b44a0");
int ret0_44c0(void) __asm__("FUN_080b44c0");
void base_dtor(void **p) __asm__("FUN_080b44e0");
void base_ddtor(void **p) __asm__("FUN_080b4500");
void base_ddtor2(void **p) __asm__("FUN_080b4520");
void base2_dtor(void **p) __asm__("FUN_080b4540");
int add_ref(char *p) __asm__("FUN_080b4560");
int add_ref_vt(char *p) __asm__("FUN_080b4580");
int release(char *p) __asm__("FUN_080b45a0");
int release_vt(char *p) __asm__("FUN_080b45e0");
int t_4600(char *p) __asm__("FUN_080b4600");
int t_4620(char *p) __asm__("FUN_080b4620");
int t_4640(char *p) __asm__("FUN_080b4640");
int t_4660(char *p) __asm__("FUN_080b4660");
int t_4680(char *p) __asm__("FUN_080b4680");
int t_46a0(char *p) __asm__("FUN_080b46a0");
int t_46c0(char *p) __asm__("FUN_080b46c0");
int t_46e0(char *p) __asm__("FUN_080b46e0");
int t_4700(char *p) __asm__("FUN_080b4700");

void nop_4360(void)
{
}

void nop_4380(void)
{
}

void post_10(void *p, int a)
{
    struct msg32 m;

    m.type = 10;
    m.arg = a;
    msg_post(p, &m);
}

void post_11(void *p, int a)
{
    struct msg32 m;

    m.type = 11;
    m.arg = a;
    msg_post(p, &m);
}

void post_14(void *p, int a)
{
    struct msg32 m;

    m.type = 14;
    m.arg = a;
    msg_post(p, &m);
}

void post_12(void *p)
{
    struct msg32 m;

    m.type = 12;
    msg_post(p, &m);
}

void post_13(void *p)
{
    struct msg32 m;

    m.type = 13;
    msg_post(p, &m);
}

int ret0_4440(void)
{
    return 0;
}

int ret0_4460(void)
{
    return 0;
}

int ret0_4480(void)
{
    return 0;
}

int ret0_44a0(void)
{
    return 0;
}

int ret0_44c0(void)
{
    return 0;
}

void base_dtor(void **p)
{
    *p = (void *)0x082a6a9c;
}

void base_ddtor(void **p)
{
    *p = (void *)0x082a6a9c;
    op_delete(p);
}

void base_ddtor2(void **p)
{
    *p = (void *)0x082a5d7c;
    op_delete(p);
}

void base2_dtor(void **p)
{
    *p = (void *)0x082a5d7c;
}

int add_ref(char *p)
{
    int *c = (int *)(p + 4);

    return ++c[1];
}

int add_ref_vt(char *p)
{
    return add_ref(p + *(int *)(*(char **)p - 12));
}

int release(char *p)
{
    int *c = (int *)(p + 4);
    int r = --c[1];

    if (r == 0)
        if (p != 0)
            ((void (*)(char *))(*(void ***)p)[3])(p);
    return r;
}

int release_vt(char *p)
{
    return release(p + *(int *)(*(char **)p - 16));
}

int t_4600(char *p)
{
    return t_80b1c80(p + *(int *)(*(char **)p - 20));
}

int t_4620(char *p)
{
    return t_80b1c80(p - 12);
}

int t_4640(char *p)
{
    return t_80b1c80(p - 4);
}

int t_4660(char *p)
{
    return t_80b20a0(p + *(int *)(*(char **)p - 20));
}

int t_4680(char *p)
{
    return t_80b20a0(p - 12);
}

int t_46a0(char *p)
{
    return t_80b20a0(p - 4);
}

int t_46c0(char *p)
{
    return t_80b2cc0(p - 12);
}

int t_46e0(char *p)
{
    return t_80b2d00(p - 12);
}

int t_4700(char *p)
{
    return t_80b2d20(p - 12);
}
