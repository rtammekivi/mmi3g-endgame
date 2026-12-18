/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct V093a5e6c {
    virtual void p0(); 
    virtual void call();
};
struct O093a5e6c { const void *vp; char pad[16]; V093a5e6c *p; };
extern const char vt093a5e6c[] __asm__("s_09a24938");
void base093a5e6c(O093a5e6c *) __asm__("FUN_093a6db8");
void del093a5e6c(O093a5e6c *) __asm__("FUN_0807e414");
void f093a5e6c(O093a5e6c *s) __asm__("FUN_093a5e6c");
void f093a5e6c(O093a5e6c *s)
{
    s->vp = vt093a5e6c;
    if (s->p) {
        s->p->call();
        s->p = 0;
    }
    base093a5e6c(s);
    del093a5e6c(s);
}
