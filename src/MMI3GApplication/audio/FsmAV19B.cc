/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Q08364258 { int a, b, c, d; };
int h08347cec(int, Q08364258 *) __asm__("FUN_08347cec");
void g0834d40c(int, Q08364258 *, int *, int *) __asm__("FUN_0834d40c");
void f08364258(char *self) __asm__("FUN_08364258");
void f0836446c(char *self, int *p) __asm__("FUN_0836446c");

void f08364258(char *self)
{
    Q08364258 q;
    q.a = 4;
    register int o __asm__("r2") = *(int *)(self + 0x27c);
    int t = o + 0x90c;
    int x = *(int *)(o + 0xdc);
    int y = h08347cec(o, &q);
    g0834d40c(t, &q, &x, &y);
}

void f0836446c(char *self, int *p)
{
    Q08364258 q;
    q.a = 3;
    q.b = *p;
    register int o __asm__("r2") = *(int *)(self + 0x27c);
    int t = o + 0x90c;
    int x = *(int *)(o + 0xd8);
    int y = h08347cec(o, &q);
    g0834d40c(t, &q, &x, &y);
}
