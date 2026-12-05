/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
void *gj_ctx_02be0(char *p) __asm__("FUN_08202be0");
void *gj_ctx_02c00(char *p) __asm__("FUN_08202c00");
void *gj_ctx_02d20(char *p) __asm__("FUN_08202d20");
unsigned short gj_sub_alang(void *s) __asm__("FUN_08260f20");
int gj_sub_alang_ext(void *s) __asm__("FUN_08260f40");
unsigned short gj_a_lang(char *a) __asm__("FUN_0812c920");
int gj_a_ext(char *a) __asm__("FUN_0812c940");
int gj_pg_valid(void *s, int n) __asm__("FUN_0826a8e0");
unsigned short gj_sub_slang(void *s) __asm__("FUN_08260f60");
unsigned short gj_sp_lang(char *a) __asm__("FUN_0812cac0");
int gj_sp_ext(char *a) __asm__("FUN_0812cae0");
int gj_sub_slang_ext(void *s) __asm__("FUN_08260f80");
int gj_pg_valid2(void *s, int n) __asm__("FUN_0826a900");

static inline int gj_a_count(char *p)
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

static inline char *gj_a_attr(char *p, int n)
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

int gj_ctx_first(char *p) __asm__("FUN_082044a0");
int gj_ctx_first(char *p)
{
    if (gj_a_count(p) == 0)
        return 15;
    unsigned short lang = gj_sub_alang(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    int ext = gj_sub_alang_ext(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    for (unsigned i = 0; i < (unsigned)gj_a_count(p); i++) {
        char *a = gj_a_attr(p, i);
        if (gj_a_lang(a) == lang && gj_a_ext(a) == ext && gj_pg_valid(gj_ctx_02d20(p), i))
            return i;
    }
    for (unsigned j = 0; j < (unsigned)gj_a_count(p); j++) {
        if (gj_a_lang(gj_a_attr(p, j)) == lang && gj_pg_valid(gj_ctx_02d20(p), j))
            return j;
    }
    for (unsigned k = 0; k < (unsigned)gj_a_count(p); k++) {
        if (gj_a_ext(gj_a_attr(p, k)) == ext && gj_pg_valid(gj_ctx_02d20(p), k))
            return k;
    }
    return 0;
}

static inline int gj_sp_count(char *p)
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

static inline char *gj_sp_attr(char *p, int n)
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

int gj_ctx_alt1(char *p) __asm__("FUN_08204aa0");
int gj_ctx_alt1(char *p)
{
    if (gj_sp_count(p) == 0)
        return 62;
    unsigned short lang = gj_sub_slang(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    int ext = gj_sub_slang_ext(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    for (unsigned i = 0; i < (unsigned)gj_sp_count(p); i++) {
        char *a = gj_sp_attr(p, i);
        if (gj_sp_lang(a) == lang && gj_sp_ext(a) == ext && gj_pg_valid2(gj_ctx_02d20(p), i))
            return i;
    }
    for (unsigned j = 0; j < (unsigned)gj_sp_count(p); j++) {
        if (gj_sp_lang(gj_sp_attr(p, j)) == lang && gj_pg_valid2(gj_ctx_02d20(p), j))
            return j;
    }
    for (unsigned k = 0; k < (unsigned)gj_sp_count(p); k++) {
        if (gj_sp_ext(gj_sp_attr(p, k)) == ext && gj_pg_valid2(gj_ctx_02d20(p), k))
            return k;
    }
    return 0;
}

int gj_ctx_alt2(char *p) __asm__("FUN_082050a0");
int gj_ctx_alt2(char *p)
{
    if (gj_sp_count(p) == 0)
        return 62;
    unsigned short lang = gj_sub_slang(gj_cfg_sub_c(((gj_If *)p)->f3()->f11()));
    for (unsigned i = 0; i < (unsigned)gj_sp_count(p); i++) {
        char *a = gj_sp_attr(p, i);
        if (__builtin_expect(gj_sp_lang(a) == lang && gj_sp_ext(a) == 9 && gj_pg_valid2(gj_ctx_02d20(p), i), 0))
            return i;
    }
    for (unsigned j = 0; j < (unsigned)gj_sp_count(p); j++) {
        if (gj_sp_ext(gj_sp_attr(p, j)) == 9 && gj_pg_valid2(gj_ctx_02d20(p), j))
            return j;
    }
    return 0;
}
