/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
int c0873be70(char *, char *) __asm__("FUN_080641d0");
char *f0873be70(char *d, char *s) __asm__("FUN_0873be70");
char *f0873be70(char *d, char *s)
{
    if (d != s) {
        *d = *s;
        c0873be70(d + 4, s + 4);
    }
    return d;
}

int c0874578c(char *, char *) __asm__("FUN_08744bc8");
char *f0874578c(char *d, char *s) __asm__("FUN_0874578c");
char *f0874578c(char *d, char *s)
{
    if (d != s) {
        *d = *s;
        c0874578c(d + 4, s + 4);
    }
    return d;
}

struct E087367ce { short h; int i; };
int f087367ce(const E087367ce *a, const E087367ce *b) __asm__("FUN_087367ce");
int f087367ce(const E087367ce *a, const E087367ce *b)
{
    int r = 1;
    if (a != b) {
        r = a->h == b->h;
        if (r)
            r = a->i == b->i;
    }
    return r;
}

struct E08739494 { char h; int i; };
int f08739494(const E08739494 *a, const E08739494 *b) __asm__("FUN_08739494");
int f08739494(const E08739494 *a, const E08739494 *b)
{
    int r = 1;
    if (a != b) {
        char x = a->h;
        char y = b->h;
        r = y == x;
        if (r)
            r = a->i == b->i;
    }
    return r;
}

int c0873688c(char *, char *) __asm__("FUN_080641d0");
char *f0873688c(char *d, char *s) __asm__("FUN_0873688c");
char *f0873688c(char *d, char *s)
{
    if (s != d) {
        c0873688c(d, s);
        c0873688c(d + 4, s + 4);
        *(int *)(d + 8) = *(int *)(s + 8);
    }
    return d;
}

int c08736b08(char *, int *) __asm__("FUN_080641d0");
int *f08736b08(int *d, int *s) __asm__("FUN_08736b08");
int *f08736b08(int *d, int *s)
{
    int *o = s;
    if (s != d) {
        *d = *s++;
        c08736b08((char *)(d + 1), s);
        d[2] = o[2];
    }
    return d;
}

void g0873bd68(int, int, int, int) __asm__("FUN_0873bc84");
void f0873bd68(char *self, int, int c) __asm__("FUN_0873bd68");
void f0873bd68(char *self, int, int c)
{
    unsigned char *p = (unsigned char *)(self + 4);
    int x = *p++;
    int y = *p;
    g0873bd68(x, y, c, 0);
}

int h08745830(char *) __asm__("FUN_08745118");
void g08745830(char *, int, int) __asm__("FUN_087457b8");
int f08745830(char *self) __asm__("FUN_08745830");
int f08745830(char *self)
{
    int r = h08745830(self);
    int ok = r != -1;
    if (ok)
        g08745830(self, r, r);
    return ok;
}

