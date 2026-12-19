/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S081cfbb4 { int a, b; char c; S081cfbb4 &operator=(const S081cfbb4 &o) __asm__("FUN_081cfbb4"); };
S081cfbb4 &S081cfbb4::operator=(const S081cfbb4 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
    }
    return *this;
}

struct S081de6a2 { int a, b; char c; S081de6a2 &operator=(const S081de6a2 &o) __asm__("FUN_081de6a2"); };
S081de6a2 &S081de6a2::operator=(const S081de6a2 &o)
{
    if (&o != this) {
        a = o.a;
        b = o.b;
        c = o.c;
    }
    return *this;
}
