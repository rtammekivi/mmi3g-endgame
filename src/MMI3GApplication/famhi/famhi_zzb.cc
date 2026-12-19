/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S08e64f78 { int v[2]; S08e64f78(const S08e64f78 &); };
struct I08e64f78 {
    virtual void p0();
    virtual void p1();
    virtual S08e64f78 get();
};
S08e64f78 f08e64f78(char *self) __asm__("FUN_08e64f78");
S08e64f78 f08e64f78(char *self)
{
    return (*(I08e64f78 **)(self + 4))->get();
}

struct S08e652cc { int v[2]; S08e652cc(const S08e652cc &); };
struct I08e652cc {
    virtual void p0();
    virtual void p1();
    virtual S08e652cc get();
};
S08e652cc f08e652cc(char *self) __asm__("FUN_08e652cc");
S08e652cc f08e652cc(char *self)
{
    return (*(I08e652cc **)(self + 4))->get();
}
