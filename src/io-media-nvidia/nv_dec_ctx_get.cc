/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
void *gj_cfg_sub_c(void *p) __asm__("FUN_08205b00");
unsigned gj_sub_cur(void *s) __asm__("FUN_08260bc0");
int gj_trk_open(void *s) __asm__("FUN_082678c0");
int gj_pg_valid(void *s, int n) __asm__("FUN_0826a8e0");
int gj_pg_get(void *s, int n) __asm__("FUN_0826a920");
int gj_ctx_first(char *p) __asm__("FUN_082044a0");

void *gj_ctx_02be0(char *p) __asm__("FUN_08202be0");
void *gj_ctx_02be0(char *p)
{
    return p + 0x8;
}

void *gj_ctx_02c00(char *p) __asm__("FUN_08202c00");
void *gj_ctx_02c00(char *p)
{
    return p + 0xb74;
}

void *gj_ctx_02c20(char *p) __asm__("FUN_08202c20");
void *gj_ctx_02c20(char *p)
{
    return p + 0x8cb0;
}

void *gj_ctx_02c40(char *p) __asm__("FUN_08202c40");
void *gj_ctx_02c40(char *p)
{
    return p + 0x997c;
}

void *gj_ctx_02c60(char *p) __asm__("FUN_08202c60");
void *gj_ctx_02c60(char *p)
{
    return p + 0x9b50;
}

void *gj_ctx_02c80(char *p) __asm__("FUN_08202c80");
void *gj_ctx_02c80(char *p)
{
    return p + 0x9b50;
}

void *gj_ctx_02ca0(char *p) __asm__("FUN_08202ca0");
void *gj_ctx_02ca0(char *p)
{
    return p + 0x10e2c;
}

void *gj_ctx_02cc0(char *p) __asm__("FUN_08202cc0");
void *gj_ctx_02cc0(char *p)
{
    return p + 0x10e2c;
}

void *gj_ctx_02ce0(char *p) __asm__("FUN_08202ce0");
void *gj_ctx_02ce0(char *p)
{
    return p + 0xab54;
}

void *gj_ctx_02d00(char *p) __asm__("FUN_08202d00");
void *gj_ctx_02d00(char *p)
{
    return p + 0xab54;
}

void *gj_ctx_02d20(char *p) __asm__("FUN_08202d20");
void *gj_ctx_02d20(char *p)
{
    return p + 0x606c;
}

void *gj_ctx_02d40(char *p) __asm__("FUN_08202d40");
void *gj_ctx_02d40(char *p)
{
    return p + 0x606c;
}

void *gj_ctx_02d60(char *p) __asm__("FUN_08202d60");
void *gj_ctx_02d60(char *p)
{
    return p + 0x81c8;
}

void *gj_ctx_02d80(char *p) __asm__("FUN_08202d80");
void *gj_ctx_02d80(char *p)
{
    return p + 0x8520;
}

void *gj_ctx_02da0(char *p) __asm__("FUN_08202da0");
void *gj_ctx_02da0(char *p)
{
    return p + 0x8760;
}

void *gj_ctx_02dc0(char *p) __asm__("FUN_08202dc0");
void *gj_ctx_02dc0(char *p)
{
    return p + 0x8210;
}

int gj_ctx_02de0(char *p) __asm__("FUN_08202de0");
int gj_ctx_02de0(char *p)
{
    if (gj_cfg_state(((gj_If *)p)->f3()->f11()) == 3)
        return 0;
    return *(int *)(p + 0x15300);
}

int gj_ctx_02e20(char *p) __asm__("FUN_08202e20");
int gj_ctx_02e20(char *p)
{
    if (gj_cfg_state(((gj_If *)p)->f3()->f11()) == 6)
        return 0;
    return *(int *)(p + 0x15304);
}

int gj_ctx_02e60(char *p) __asm__("FUN_08202e60");
int gj_ctx_02e60(char *p)
{
    return *(int *)(p + 0x15308);
}

char *gj_ctx_e80(char *p) __asm__("FUN_08202e80");
char *gj_ctx_e80(char *p)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 3:
        return (char *)gj_ctx_02be0(p) + 44;
    case 4:
        return (char *)gj_ctx_02c00(p) + 44;
    case 5:
        return (char *)gj_ctx_02c00(p) + 70;
    case 6:
        return p + 0x8cd4;
    case 7:
        return (char *)gj_ctx_02c00(p) + 70;
    }
    return 0;
}

char *gj_ctx_f40(char *p, int n) __asm__("FUN_08202f40");
char *gj_ctx_f40(char *p, int n)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 3:
        return (char *)gj_ctx_02be0(p) + 52;
    case 4:
        return (char *)gj_ctx_02c00(p) + 52;
    case 5:
        return (char *)gj_ctx_02c00(p) + 76 + n * 6;
    case 6:
        return p + 0x8ce8;
    case 7:
        return (char *)gj_ctx_02c00(p) + 76 + n * 6;
    }
    return 0;
}

char *gj_ctx_040(char *p, int n) __asm__("FUN_08203040");
char *gj_ctx_040(char *p, int n)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 5:
    case 7:
        return (char *)gj_ctx_02c00(p) + 0x140 + n * 24;
    case 3:
    case 4:
    case 6:
        return 0;
    }
    return 0;
}

char *gj_ctx_100(char *p, int n) __asm__("FUN_08203100");
char *gj_ctx_100(char *p, int n)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 3:
        return (char *)gj_ctx_02be0(p) + 64;
    case 4:
        return (char *)gj_ctx_02c00(p) + 64;
    case 5:
        return (char *)gj_ctx_02c00(p) + 0x80 + n * 6;
    case 6:
        return p + 0x8cdc;
    case 7:
        return (char *)gj_ctx_02c00(p) + 0x80 + n * 6;
    }
    return 0;
}

unsigned gj_ctx_200(char *p, unsigned n) __asm__("FUN_08203200");
unsigned gj_ctx_200(char *p, unsigned n)
{
    if (n == 0)
        n = gj_sub_cur(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    return ((unsigned char *)p)[n * 12 + 81];
}

int gj_ctx_280(char *p, unsigned n) __asm__("FUN_08203280");
int gj_ctx_280(char *p, unsigned n)
{
    if (((unsigned char *)p)[n * 12 + 86] == *(unsigned *)(p + 0x15300))
        return gj_trk_open(p + 0xb7c);
    return 0;
}

unsigned gj_ctx_2c0(char *p, unsigned n) __asm__("FUN_082032c0");
unsigned gj_ctx_2c0(char *p, unsigned n)
{
    unsigned char *e = (unsigned char *)p + n * 12;
    if (e[86] == *(unsigned *)(p + 0x15300))
        return *(unsigned *)(p + 0xd78 + e[87] * 8);
    return *(unsigned short *)(e + 82);
}

unsigned gj_ctx_320(char *p, unsigned n)
{
    for (unsigned i = 0; i < *(unsigned short *)(p + 0x8cf8); i++) {
        unsigned char *e = (unsigned char *)p + 0x8cfc + i * 16;
        if ((e[0] & 15) == n)
            return e[1];
    }
    return 0;
}

int gj_ctx_380(char *p)
{
    return 0;
}

int gj_ctx_3a0(char *p) __asm__("FUN_082033a0");
int gj_ctx_3a0(char *p)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 3:
        return *(int *)((char *)gj_ctx_02be0(p) + 48);
    case 4:
        return *(int *)((char *)gj_ctx_02c00(p) + 48);
    case 5:
        return *(int *)((char *)gj_ctx_02c00(p) + 72);
    }
    return 0;
}

int gj_ctx_440(char *p) __asm__("FUN_08203440");
int gj_ctx_440(char *p)
{
    switch (gj_cfg_state(((gj_If *)p)->f3()->f11())) {
    case 3:
        return *(int *)((char *)gj_ctx_02be0(p) + 60);
    case 4:
        return *(int *)((char *)gj_ctx_02c00(p) + 60);
    case 5:
        return *(int *)((char *)gj_ctx_02c00(p) + 124);
    }
    return 0;
}
