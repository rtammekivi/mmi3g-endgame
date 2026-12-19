/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *g2086c2dbc(char *, int) __asm__("FUN_086c2d6c");
void g4086c2dbc(char *, char *) __asm__("FUN_08093164");
void h086c2dbc(char *self, int *p, int q) __asm__("FUN_086c2dbc");
void h086c2dbc(char *self, int *p, int q)
{
    char *o = g2086c2dbc(self, 5);
    *(int *)(o + 56) = *p;
    *(int *)(o + 60) = q;
    g4086c2dbc(self, o);
}
