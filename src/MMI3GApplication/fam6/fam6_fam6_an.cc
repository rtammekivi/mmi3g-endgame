/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g088ced1c(char *, int) __asm__("FUN_088cec34");
void h088ced1c(char *, int *, int *) __asm__("FUN_0917ae94");
void f088ced1c(char *self, int a, int c) __asm__("FUN_088ced1c");
void f088ced1c(char *self, int a, int c)
{
    char *p = self + 20;
    int k[2];
    k[1] = c;
    k[0] = g088ced1c(self, a);
    h088ced1c(p, &k[0], &k[1]);
}

