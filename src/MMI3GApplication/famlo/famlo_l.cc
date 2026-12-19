/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X0829bb30 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); 
    virtual int run(int v);
};
extern X0829bb30 *obj0829bb30 __asm__("d_09cafd0c");
int f0829bb30(int a, int b) __asm__("FUN_0829bb30");
int f0829bb30(int a, int b)
{
    return obj0829bb30->run(a | (b == 1)) ? 0 : -1;
}

struct X0829bc30 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); 
    virtual int run(int v);
};
extern X0829bc30 *obj0829bc30 __asm__("d_09cafd0c");
int f0829bc30(int a, int b) __asm__("FUN_0829bc30");
int f0829bc30(int a, int b)
{
    return obj0829bc30->run(a | (b == 1)) ? 0 : -1;
}

struct X0829bd50 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int run(int v);
};
extern X0829bd50 *obj0829bd50 __asm__("d_09cafd0c");
int f0829bd50(int a, int b) __asm__("FUN_0829bd50");
int f0829bd50(int a, int b)
{
    return obj0829bd50->run(a | (b == 1)) ? 0 : -1;
}

struct X0829bd80 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); 
    virtual int run(int v);
};
extern X0829bd80 *obj0829bd80 __asm__("d_09cafd0c");
int f0829bd80(int a, int b) __asm__("FUN_0829bd80");
int f0829bd80(int a, int b)
{
    return obj0829bd80->run(a | (b == 1)) ? 0 : -1;
}
