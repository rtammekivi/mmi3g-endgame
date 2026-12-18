/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */


struct B0814ea68 { char b[-(-104)]; };

void c0814ea68(B0814ea68 *) __asm__("FUN_08131118");
void g0814ea68(char *, int, B0814ea68 *) __asm__("FUN_0814e9e8");
void d0814ea68(B0814ea68 *) __asm__("FUN_0812fe48");
void f0814ea68(char *self) __asm__("FUN_0814ea68");
void f0814ea68(char *self)
{
    B0814ea68 b;
    c0814ea68(&b);
    g0814ea68(self, 0, &b);
    d0814ea68(&b);
}
