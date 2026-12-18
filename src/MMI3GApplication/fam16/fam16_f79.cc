/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K086637f0 { char b[16]; };
void kc086637f0(K086637f0 *) __asm__("FUN_0865bcac");
void kd086637f0(K086637f0 *) __asm__("FUN_0865bcc8");
int find086637f0(char *, K086637f0 *) __asm__("FUN_0865f834");
char *at086637f0(char *, int) __asm__("FUN_0865c7e0");
int use086637f0(char *, K086637f0 *) __asm__("FUN_0865bce0");
int other086637f0(char *, K086637f0 *) __asm__("FUN_0866377c");
void f086637f0(char *self) __asm__("FUN_086637f0");
void f086637f0(char *self)
{
    K086637f0 k;
    kc086637f0(&k);
    int i = find086637f0(self, &k);
    if (i >= 0)
        use086637f0(at086637f0(self, i), &k);
    else
        other086637f0(self, &k);
    kd086637f0(&k);
}
