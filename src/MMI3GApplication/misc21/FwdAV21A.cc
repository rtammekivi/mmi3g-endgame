/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern int vt0843e628[] __asm__("d_09519c24");
extern int vt0843e628b[] __asm__("d_09519c58");
void del(void *) __asm__("FUN_0807e414");
void s0843e628(int *) __asm__("FUN_0843fa34");
void b0843e628(int *) __asm__("FUN_080b43a4");
void f0843e628(int *self) __asm__("FUN_0843e628");

char *at084383b8(char *, int) __asm__("FUN_084383b8");
char *f084383f0(char *l, int i) __asm__("FUN_084383f0");
void g08439ce4(char *, int, int) __asm__("FUN_08439ce4");
void f08439d5c(char *l, int i) __asm__("FUN_08439d5c");
void g0843abd4(char *, int, int) __asm__("FUN_0843abd4");
void f0843ac4c(char *l, int i) __asm__("FUN_0843ac4c");
void g084388cc(char *, int, int, int) __asm__("FUN_084388cc");
void f084389f8(char *self, int i) __asm__("FUN_084389f8");

char *f084383f0(char *l, int i) { return at084383b8(l, i); }
void f08439d5c(char *l, int i) { g08439ce4(l, i, i); }
void f0843ac4c(char *l, int i) { g0843abd4(l, i, i); }
void f084389f8(char *self, int i) { g084388cc(self, *(int *)self, 1, i); }

void f0843e628(int *self)
{
    self[0] = (int)vt0843e628;
    self[4] = (int)vt0843e628b;
    if (self[12])
        del((void *)self[12]);
    s0843e628(self + 17);
    b0843e628(self);
    del(self);
}
