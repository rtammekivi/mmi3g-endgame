/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *mk08fb2e70(char *, int) __asm__("FUN_08fb29ac");
int set08fb2e70(char *, void *) __asm__("FUN_080641d0");
void snd08fb2e70(char *, char *) __asm__("FUN_08093164");
void f08fb2e70(char *self, void *a) __asm__("FUN_08fb2e70");
void f08fb2e70(char *self, void *a)
{
    char *m = mk08fb2e70(self, 5);
    char *q = m + 56;
    set08fb2e70(q + 96, a);
    snd08fb2e70(self, m);
}
