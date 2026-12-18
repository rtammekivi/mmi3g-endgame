/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct V08654074 {
    virtual void p0(); 
    virtual void call();
};
struct O08654074 { const void *vp; char pad[4]; V08654074 *p; };
extern const char vt08654074[] __asm__("d_095b24bc");
void base08654074(O08654074 *) __asm__("FUN_086c4e54");
void del08654074(O08654074 *) __asm__("FUN_0807e414");
void f08654074(O08654074 *s) __asm__("FUN_08654074");
void f08654074(O08654074 *s)
{
    s->vp = vt08654074;
    if (s->p) {
        s->p->call();
        s->p = 0;
    }
    base08654074(s);
    del08654074(s);
}
