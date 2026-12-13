/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Q083641e0 { int a, b, c, d; };
int h08347cec(int, Q083641e0 *) __asm__("FUN_08347cec");
void g0834d40c(int, Q083641e0 *, int *, int *) __asm__("FUN_0834d40c");
void f083641e0(char *self, int *p, int *q) __asm__("FUN_083641e0");
void f08364418(char *self, int *p) __asm__("FUN_08364418");

void f083641e0(char *self, int *p, int *r)
{
    Q083641e0 q;
    q.a = 6;
    q.b = *p;
    q.c = *r;
    register int o __asm__("r2") = *(int *)(self + 0x27c);
    int t = o + 0x90c;
    int x = *(int *)(o + 0xe4);
    int y = h08347cec(o, &q);
    g0834d40c(t, &q, &x, &y);
}

void f08364418(char *self, int *p)
{
    Q083641e0 q;
    q.a = 2;
    q.b = *p;
    register int o __asm__("r2") = *(int *)(self + 0x27c);
    int t = o + 0x90c;
    int x = *(int *)(o + 0xd4);
    int y = h08347cec(o, &q);
    g0834d40c(t, &q, &x, &y);
}
