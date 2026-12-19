/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S086936b8C1EPKc=0x08609af8 _ZN9S086936b8C1ERKS_=0x08609b84 _ZN9S0869373cC1EPKc=0x08609af8 _ZN9S0869373cC1ERKS_=0x08609b84 _ZN9S086937c0C1EPKc=0x08609af8 _ZN9S086937c0C1ERKS_=0x08609b84 _ZN9S08696490C1EPKc=0x08609af8 _ZN9S08696490C1ERKS_=0x08609b84 _ZN9S08696514C1EPKc=0x08609af8 _ZN9S08696514C1ERKS_=0x08609b84 _ZN9S08696598C1EPKc=0x08609af8 _ZN9S08696598C1ERKS_=0x08609b84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S086936b8 {
    S086936b8(const char *);
    S086936b8(const S086936b8 &);
    char *p;
};
extern const char m086936b8[] __asm__("s_095be304");
int count086936b8(char *) __asm__("FUN_08692b28");
void *at086936b8(char *, int) __asm__("FUN_086936a0");
char *get086936b8(void *) __asm__("FUN_0869281c");
S086936b8 f086936b8(char *self, int k) __asm__("FUN_086936b8");
S086936b8 f086936b8(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count086936b8(l))
        return *(S086936b8 *)(get086936b8(at086936b8(l, k)) + 40);
    return S086936b8(m086936b8);
}

struct S0869373c {
    S0869373c(const char *);
    S0869373c(const S0869373c &);
    char *p;
};
extern const char m0869373c[] __asm__("s_095be304");
int count0869373c(char *) __asm__("FUN_08692b28");
void *at0869373c(char *, int) __asm__("FUN_086936a0");
char *get0869373c(void *) __asm__("FUN_0869281c");
S0869373c f0869373c(char *self, int k) __asm__("FUN_0869373c");
S0869373c f0869373c(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count0869373c(l))
        return *(S0869373c *)(get0869373c(at0869373c(l, k)) + 28);
    return S0869373c(m0869373c);
}

struct S086937c0 {
    S086937c0(const char *);
    S086937c0(const S086937c0 &);
    char *p;
};
extern const char m086937c0[] __asm__("s_095be304");
int count086937c0(char *) __asm__("FUN_08692b28");
void *at086937c0(char *, int) __asm__("FUN_086936a0");
char *get086937c0(void *) __asm__("FUN_0869281c");
S086937c0 f086937c0(char *self, int k) __asm__("FUN_086937c0");
S086937c0 f086937c0(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count086937c0(l))
        return *(S086937c0 *)(get086937c0(at086937c0(l, k)) + 16);
    return S086937c0(m086937c0);
}

struct S08696490 {
    S08696490(const char *);
    S08696490(const S08696490 &);
    char *p;
};
extern const char m08696490[] __asm__("s_095be3fc");
int count08696490(char *) __asm__("FUN_08695900");
void *at08696490(char *, int) __asm__("FUN_08696478");
char *get08696490(void *) __asm__("FUN_086955f4");
S08696490 f08696490(char *self, int k) __asm__("FUN_08696490");
S08696490 f08696490(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count08696490(l))
        return *(S08696490 *)(get08696490(at08696490(l, k)) + 40);
    return S08696490(m08696490);
}

struct S08696514 {
    S08696514(const char *);
    S08696514(const S08696514 &);
    char *p;
};
extern const char m08696514[] __asm__("s_095be3fc");
int count08696514(char *) __asm__("FUN_08695900");
void *at08696514(char *, int) __asm__("FUN_08696478");
char *get08696514(void *) __asm__("FUN_086955f4");
S08696514 f08696514(char *self, int k) __asm__("FUN_08696514");
S08696514 f08696514(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count08696514(l))
        return *(S08696514 *)(get08696514(at08696514(l, k)) + 28);
    return S08696514(m08696514);
}

struct S08696598 {
    S08696598(const char *);
    S08696598(const S08696598 &);
    char *p;
};
extern const char m08696598[] __asm__("s_095be3fc");
int count08696598(char *) __asm__("FUN_08695900");
void *at08696598(char *, int) __asm__("FUN_08696478");
char *get08696598(void *) __asm__("FUN_086955f4");
S08696598 f08696598(char *self, int k) __asm__("FUN_08696598");
S08696598 f08696598(char *self, int k)
{
    if (k == -1)
        k = (signed char)*(int *)(self + 80);
    char *l = self + 12;
    if (k < count08696598(l))
        return *(S08696598 *)(get08696598(at08696598(l, k)) + 16);
    return S08696598(m08696598);
}
