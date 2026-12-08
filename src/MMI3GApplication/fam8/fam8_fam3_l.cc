/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E086bd7d4 { int a, b; };
int chk086bd7d4(char *, int, int, int) __asm__("FUN_08084924");
int cp086bd7d4(E086bd7d4 *, E086bd7d4 *) __asm__("FUN_086bcd5c");
void f086bd7d4(char *self, int a, int b) __asm__("FUN_086bd7d4");
void f086bd7d4(char *self, int a, int b)
{
    if (chk086bd7d4(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp086bd7d4(*(E086bd7d4 **)(self + 8) + d, *(E086bd7d4 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}
