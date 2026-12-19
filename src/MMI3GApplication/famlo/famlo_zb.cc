/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X08308524 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual void set(const int &v);
};
void f08308524(char *p) __asm__("FUN_08308524");
void f08308524(char *p)
{
    ((X08308524 *)(p + 240))->set(1);
}

struct X0830855c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual void set(const int &v);
};
void f0830855c(char *p) __asm__("FUN_0830855c");
void f0830855c(char *p)
{
    ((X0830855c *)(p + 240))->set(0);
}

struct X08308594 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual void set(const int &v);
};
void f08308594(char *p) __asm__("FUN_08308594");
void f08308594(char *p)
{
    ((X08308594 *)(p + 240))->set(3);
}
