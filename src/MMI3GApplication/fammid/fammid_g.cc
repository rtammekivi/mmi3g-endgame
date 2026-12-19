/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9E08316400C1Ei=0x08315e74 _ZN9H08316400C1EP9E08316400=0x08315bf0 _ZN9H08316400D1Ev=0x083161f8 _Znwj=0x0807e738 _ZN9E08316484C1Ei=0x08315e74 _ZN9H08316484C1EP9E08316484=0x08315bf0 _ZN9H08316484D1Ev=0x083161f8 _Znwj=0x0807e738 _ZN9E08316508C1Ei=0x08315e74 _ZN9H08316508C1EP9E08316508=0x08315bf0 _ZN9H08316508D1Ev=0x083161f8 _Znwj=0x0807e738 _ZN9E0831658cC1Ei=0x08315e74 _ZN9H0831658cC1EP9E0831658c=0x08315bf0 _ZN9H0831658cD1Ev=0x083161f8 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E08316400 {
    E08316400(int v);
    char m[96];
};
struct H08316400 {
    H08316400(E08316400 *e);
    ~H08316400();
    E08316400 *get() __asm__("FUN_08315cb4");
    void *p;
};
int mk08316400(void *a) __asm__("FUN_08315c5c");
void set08316400(E08316400 *e, void *b) __asm__("FUN_08315b3e");
int add08316400(void *a, H08316400 &h) __asm__("FUN_08316338");
void f08316400(void *a, void *b) __asm__("FUN_08316400");
void f08316400(void *a, void *b)
{
    int v = mk08316400(a);
    H08316400 h(new E08316400(v));
    set08316400(h.get(), b);
    add08316400(a, h);
}

struct E08316484 {
    E08316484(int v);
    char m[96];
};
struct H08316484 {
    H08316484(E08316484 *e);
    ~H08316484();
    E08316484 *get() __asm__("FUN_08315cb4");
    void *p;
};
int mk08316484(void *a) __asm__("FUN_08315c5c");
void set08316484(E08316484 *e, void *b) __asm__("FUN_08315b2c");
int add08316484(void *a, H08316484 &h) __asm__("FUN_08316338");
void f08316484(void *a, void *b) __asm__("FUN_08316484");
void f08316484(void *a, void *b)
{
    int v = mk08316484(a);
    H08316484 h(new E08316484(v));
    set08316484(h.get(), b);
    add08316484(a, h);
}

struct E08316508 {
    E08316508(int v);
    char m[96];
};
struct H08316508 {
    H08316508(E08316508 *e);
    ~H08316508();
    E08316508 *get() __asm__("FUN_08315cb4");
    void *p;
};
int mk08316508(void *a) __asm__("FUN_08315c5c");
void set08316508(E08316508 *e, void *b) __asm__("FUN_08315b1a");
int add08316508(void *a, H08316508 &h) __asm__("FUN_08316338");
void f08316508(void *a, void *b) __asm__("FUN_08316508");
void f08316508(void *a, void *b)
{
    int v = mk08316508(a);
    H08316508 h(new E08316508(v));
    set08316508(h.get(), b);
    add08316508(a, h);
}

struct E0831658c {
    E0831658c(int v);
    char m[96];
};
struct H0831658c {
    H0831658c(E0831658c *e);
    ~H0831658c();
    E0831658c *get() __asm__("FUN_08315cb4");
    void *p;
};
int mk0831658c(void *a) __asm__("FUN_08315c5c");
void set0831658c(E0831658c *e, void *b) __asm__("FUN_08315d98");
int add0831658c(void *a, H0831658c &h) __asm__("FUN_08316338");
void f0831658c(void *a, void *b) __asm__("FUN_0831658c");
void f0831658c(void *a, void *b)
{
    int v = mk0831658c(a);
    H0831658c h(new E0831658c(v));
    set0831658c(h.get(), b);
    add0831658c(a, h);
}
