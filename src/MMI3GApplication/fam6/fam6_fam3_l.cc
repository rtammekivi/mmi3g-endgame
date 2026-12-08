/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E088bf5c0 { int a, b; };
int chk088bf5c0(char *, int, int, int) __asm__("FUN_08084924");
int cp088bf5c0(E088bf5c0 *, E088bf5c0 *) __asm__("FUN_088bd8a8");
void f088bf5c0(char *self, int a, int b) __asm__("FUN_088bf5c0");
void f088bf5c0(char *self, int a, int b)
{
    if (chk088bf5c0(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp088bf5c0(*(E088bf5c0 **)(self + 8) + d, *(E088bf5c0 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}

struct E08965990 { int a, b; };
int chk08965990(char *, int, int, int) __asm__("FUN_08084924");
int cp08965990(E08965990 *, E08965990 *) __asm__("FUN_08965974");
void f08965990(char *self, int a, int b) __asm__("FUN_08965990");
void f08965990(char *self, int a, int b)
{
    if (chk08965990(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp08965990(*(E08965990 **)(self + 8) + d, *(E08965990 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}

struct E0899748c { int a, b; };
int chk0899748c(char *, int, int, int) __asm__("FUN_08084924");
int cp0899748c(E0899748c *, E0899748c *) __asm__("FUN_0907bc12");
void f0899748c(char *self, int a, int b) __asm__("FUN_0899748c");
void f0899748c(char *self, int a, int b)
{
    if (chk0899748c(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp0899748c(*(E0899748c **)(self + 8) + d, *(E0899748c **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}

struct E089d30e4 { int a, b; };
int chk089d30e4(char *, int, int, int) __asm__("FUN_08084924");
int cp089d30e4(E089d30e4 *, E089d30e4 *) __asm__("FUN_089d17ac");
void f089d30e4(char *self, int a, int b) __asm__("FUN_089d30e4");
void f089d30e4(char *self, int a, int b)
{
    if (chk089d30e4(self, a, b, 779)) {
        int j = b + 1;
        int d = a;
        while (j < *(int *)self) {
            cp089d30e4(*(E089d30e4 **)(self + 8) + d, *(E089d30e4 **)(self + 8) + j);
            d++;
            j++;
        }
        *(int *)self += a - b - 1;
    }
}
