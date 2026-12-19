/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9T081ba9e0C1Ev=0x08e3bfb4 _ZN9T081ba9e0D1Ev=0x08e3c004 _ZN9T081baa34C1Ev=0x08e3bfb4 _ZN9T081baa34D1Ev=0x08e3c004 _ZN9T081baae8C1Ev=0x08e3e8a4 _ZN9T081baae8D1Ev=0x08e3e908 _ZN9T081bc080C1Ev=0x08e3bfb4 _ZN9T081bc080D1Ev=0x08e3c004 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T081ba9e0 {
    T081ba9e0();
    ~T081ba9e0();
    char d[8];
};
int get081ba9e0(char *p, T081ba9e0 &t) __asm__("FUN_08e21380");
void use081ba9e0(int o, T081ba9e0 &t) __asm__("FUN_081cc334");
void f081ba9e0(char *p) __asm__("FUN_081ba9e0");
void f081ba9e0(char *p)
{
    T081ba9e0 t;
    if (get081ba9e0(p + 172, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081ba9e0(*(int *)(q + 44), t);
    }
}

struct T081baa34 {
    T081baa34();
    ~T081baa34();
    char d[8];
};
int get081baa34(char *p, T081baa34 &t) __asm__("FUN_08e21400");
void use081baa34(int o, T081baa34 &t) __asm__("FUN_081cc378");
void f081baa34(char *p) __asm__("FUN_081baa34");
void f081baa34(char *p)
{
    T081baa34 t;
    if (get081baa34(p + 172, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081baa34(*(int *)(q + 44), t);
    }
}

struct T081baae8 {
    T081baae8();
    ~T081baae8();
    char d[20];
};
int get081baae8(char *p, T081baae8 &t) __asm__("FUN_08e21480");
void use081baae8(int o, T081baae8 &t) __asm__("FUN_081cc4d0");
void f081baae8(char *p) __asm__("FUN_081baae8");
void f081baae8(char *p)
{
    T081baae8 t;
    if (get081baae8(p + 172, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081baae8(*(int *)(q + 44), t);
    }
}

struct T081bc080 {
    T081bc080();
    ~T081bc080();
    char d[8];
};
int get081bc080(char *p, T081bc080 &t) __asm__("FUN_08e223e0");
void use081bc080(int o, T081bc080 &t) __asm__("FUN_081ce5e4");
void f081bc080(char *p) __asm__("FUN_081bc080");
void f081bc080(char *p)
{
    T081bc080 t;
    if (get081bc080(p + 172, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081bc080(*(int *)(q + 44), t);
    }
}
