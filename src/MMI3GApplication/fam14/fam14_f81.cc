/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g08193acc(char *, int, int) __asm__("FUN_0809b69c");
void f08193acc(char *, char *p) __asm__("FUN_08193acc");
void f08193acc(char *, char *p)
{
    if (p) {
        g08193acc(p + 132, 1, 0);
        g08193acc(p + 144, 1, 0);
    }
}

void g081a5888(char *, int, int) __asm__("FUN_0809b69c");
void f081a5888(char *, char *p) __asm__("FUN_081a5888");
void f081a5888(char *, char *p)
{
    if (p) {
        g081a5888(p + 132, 1, 0);
        g081a5888(p + 144, 1, 0);
    }
}
