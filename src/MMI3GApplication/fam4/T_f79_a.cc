/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K086bd750 { char b[8]; };
void kc086bd750(K086bd750 *) __asm__("FUN_086bcd1c");
void kd086bd750(K086bd750 *) __asm__("FUN_086bcd44");
int find086bd750(char *, K086bd750 *) __asm__("FUN_086bd228");
char *at086bd750(char *, int) __asm__("FUN_086bcf28");
int use086bd750(char *, K086bd750 *) __asm__("FUN_086bcd5c");
int other086bd750(char *, K086bd750 *) __asm__("FUN_086bd6dc");
void f086bd750(char *self) __asm__("FUN_086bd750");
void f086bd750(char *self)
{
    K086bd750 k;
    kc086bd750(&k);
    int i = find086bd750(self, &k);
    if (i >= 0)
        use086bd750(at086bd750(self, i), &k);
    else
        other086bd750(self, &k);
    kd086bd750(&k);
}
