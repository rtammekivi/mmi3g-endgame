/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L08db2b30 { int *at(int) __asm__("FUN_08db2a80"); void set(int, int) __asm__("FUN_08db2ab8"); };
struct V08db2b30 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int); };
typedef void (*F08db2b30)(char *, int *);
struct S08db2b30 {
    char pad[12];
    int m12;
    int m16;
    char pad2[16];
    V08db2b30 *m36;
    char *obj;
    int ptr;
    int adj;
    L08db2b30 l;
    void f() __asm__("FUN_08db2b30");
};
void S08db2b30::f()
{
    m16 = *l.at(0);
    l.set(0, 0);
    if (m36)
        m36->v4(m12);
    if (obj && ptr) {
        F08db2b30 fn = (F08db2b30)ptr;
        if (ptr & 1)
            fn = *(F08db2b30 *)(*(char **)(obj + adj) + ptr - 1);
        fn(obj + adj, &m16);
    }
}

struct L08db2c54 { int *at(int) __asm__("FUN_08db2ba4"); void set(int, int) __asm__("FUN_08db2bdc"); };
struct V08db2c54 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int); };
typedef void (*F08db2c54)(char *, int *);
struct S08db2c54 {
    char pad[12];
    int m12;
    int m16;
    char pad2[16];
    V08db2c54 *m36;
    char *obj;
    int ptr;
    int adj;
    L08db2c54 l;
    void f() __asm__("FUN_08db2c54");
};
void S08db2c54::f()
{
    m16 = *l.at(0);
    l.set(0, 0);
    if (m36)
        m36->v4(m12);
    if (obj && ptr) {
        F08db2c54 fn = (F08db2c54)ptr;
        if (ptr & 1)
            fn = *(F08db2c54 *)(*(char **)(obj + adj) + ptr - 1);
        fn(obj + adj, &m16);
    }
}

struct L08db333c { int *at(int) __asm__("FUN_08db328c"); void set(int, int) __asm__("FUN_08db32c4"); };
struct V08db333c { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int); };
typedef void (*F08db333c)(char *, int *);
struct S08db333c {
    char pad[12];
    int m12;
    int m16;
    char pad2[16];
    V08db333c *m36;
    char *obj;
    int ptr;
    int adj;
    L08db333c l;
    void f() __asm__("FUN_08db333c");
};
void S08db333c::f()
{
    m16 = *l.at(0);
    l.set(0, 0);
    if (m36)
        m36->v4(m12);
    if (obj && ptr) {
        F08db333c fn = (F08db333c)ptr;
        if (ptr & 1)
            fn = *(F08db333c *)(*(char **)(obj + adj) + ptr - 1);
        fn(obj + adj, &m16);
    }
}

struct L08dbeefc { int *at(int) __asm__("FUN_08db2e28"); void set(int, int) __asm__("FUN_08db2e60"); };
struct V08dbeefc { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int); };
typedef void (*F08dbeefc)(char *, int *);
struct S08dbeefc {
    char pad[12];
    int m12;
    int m16;
    char pad2[16];
    V08dbeefc *m36;
    char *obj;
    int ptr;
    int adj;
    L08dbeefc l;
    void f() __asm__("FUN_08dbeefc");
};
void S08dbeefc::f()
{
    m16 = *l.at(0);
    l.set(0, 0);
    if (m36)
        m36->v4(m12);
    if (obj && ptr) {
        F08dbeefc fn = (F08dbeefc)ptr;
        if (ptr & 1)
            fn = *(F08dbeefc *)(*(char **)(obj + adj) + ptr - 1);
        fn(obj + adj, &m16);
    }
}
