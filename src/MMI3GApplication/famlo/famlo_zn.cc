/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9T081c247cC1Ev=0x08e3a9fc _ZN9T081c247cD1Ev=0x08e3aab0 _ZN9T081c24f0C1Ev=0x08e3a9fc _ZN9T081c24f0D1Ev=0x08e3aab0 _ZN9T081c2688C1Ev=0x08e3a9fc _ZN9T081c2688D1Ev=0x08e3aab0 _ZN9T081c26fcC1Ev=0x08e3a9fc _ZN9T081c26fcD1Ev=0x08e3aab0 _ZN9T081c53b8C1Ev=0x081b030c _ZN9T081c53b8D1Ev=0x081b0388 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T081c247c {
    T081c247c();
    ~T081c247c();
    char d[56];
};
int get081c247c(char *p, int b, T081c247c &t) __asm__("FUN_08e25318");
void use081c247c(int o, int b, T081c247c &t) __asm__("FUN_081d8138");
void fail081c247c(char *p, int b, int code) __asm__("FUN_081c2178");
void f081c247c(char *p, int b) __asm__("FUN_081c247c");
void f081c247c(char *p, int b)
{
    T081c247c t;
    if (get081c247c(p + 172, b, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081c247c(*(int *)(q + 44), b, t);
    } else
        fail081c247c(p, b, (int)0x80000006);
}

struct T081c24f0 {
    T081c24f0();
    ~T081c24f0();
    char d[56];
};
int get081c24f0(char *p, int b, T081c24f0 &t) __asm__("FUN_08e25238");
void use081c24f0(int o, int b, T081c24f0 &t) __asm__("FUN_081d80e4");
void fail081c24f0(char *p, int b, int code) __asm__("FUN_081c2178");
void f081c24f0(char *p, int b) __asm__("FUN_081c24f0");
void f081c24f0(char *p, int b)
{
    T081c24f0 t;
    if (get081c24f0(p + 172, b, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081c24f0(*(int *)(q + 44), b, t);
    } else
        fail081c24f0(p, b, (int)0x80000005);
}

struct T081c2688 {
    T081c2688();
    ~T081c2688();
    char d[56];
};
int get081c2688(char *p, int b, T081c2688 &t) __asm__("FUN_08e24f00");
void use081c2688(int o, int b, T081c2688 &t) __asm__("FUN_081d7fa0");
void fail081c2688(char *p, int b, int code) __asm__("FUN_081c2178");
void f081c2688(char *p, int b) __asm__("FUN_081c2688");
void f081c2688(char *p, int b)
{
    T081c2688 t;
    if (get081c2688(p + 172, b, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081c2688(*(int *)(q + 44), b, t);
    } else
        fail081c2688(p, b, (int)0x80000002);
}

struct T081c26fc {
    T081c26fc();
    ~T081c26fc();
    char d[56];
};
int get081c26fc(char *p, int b, T081c26fc &t) __asm__("FUN_08e24e28");
void use081c26fc(int o, int b, T081c26fc &t) __asm__("FUN_081d7f4c");
void fail081c26fc(char *p, int b, int code) __asm__("FUN_081c2178");
void f081c26fc(char *p, int b) __asm__("FUN_081c26fc");
void f081c26fc(char *p, int b)
{
    T081c26fc t;
    if (get081c26fc(p + 172, b, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081c26fc(*(int *)(q + 44), b, t);
    } else
        fail081c26fc(p, b, (int)0x80000001);
}

struct T081c53b8 {
    T081c53b8();
    ~T081c53b8();
    char d[20];
};
int get081c53b8(char *p, int b, T081c53b8 &t) __asm__("FUN_08e20c0c");
void use081c53b8(int o, int b, T081c53b8 &t) __asm__("FUN_081dd2f0");
void fail081c53b8(char *p, int b, int code) __asm__("FUN_081c5348");
void f081c53b8(char *p, int b) __asm__("FUN_081c53b8");
void f081c53b8(char *p, int b)
{
    T081c53b8 t;
    if (get081c53b8(p + 172, b, t)) {
        char *q = p + 124;
        __asm__ volatile ("" : "+r"(q));
        use081c53b8(*(int *)(q + 44), b, t);
    } else
        fail081c53b8(p, b, (int)0x80000004);
}
