/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E084404fc { int a, b; };
int chk084404fc(char *, int, int, int) __asm__("FUN_08084924");
int cp084404fc(E084404fc *, E084404fc *) __asm__("FUN_0843fe64");
void f084404fc(char *self, int a, int b) __asm__("FUN_084404fc");
void f084404fc(char *self, int a, int b)
{
    if (chk084404fc(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp084404fc(*(E084404fc **)(self + 8) + d, *(E084404fc **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}

struct E08440574 { int a, b; };
int chk08440574(char *, int, int, int) __asm__("FUN_08084924");
int cp08440574(E08440574 *, E08440574 *) __asm__("FUN_08440114");
void f08440574(char *self, int a, int b) __asm__("FUN_08440574");
void f08440574(char *self, int a, int b)
{
    if (chk08440574(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp08440574(*(E08440574 **)(self + 8) + d, *(E08440574 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}

struct E086a2c10 { int a, b; };
int chk086a2c10(char *, int, int, int) __asm__("FUN_08084924");
int cp086a2c10(E086a2c10 *, E086a2c10 *) __asm__("FUN_0861dab8");
void f086a2c10(char *self, int a, int b) __asm__("FUN_086a2c10");
void f086a2c10(char *self, int a, int b)
{
    if (chk086a2c10(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp086a2c10(*(E086a2c10 **)(self + 8) + d, *(E086a2c10 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}
