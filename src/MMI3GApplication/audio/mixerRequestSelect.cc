/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

struct Q0836402c { int a, b, c, d; };
int h08347cec(char *, Q0836402c *) __asm__("FUN_08347cec");
void g0834d40c(char *, Q0836402c *, int *, int *) __asm__("FUN_0834d40c");
int x08346cd0(char *, int *) __asm__("FUN_08346cd0");
int x083466fc(char *, int *, int *) __asm__("FUN_083466fc");
void f0836402c(char *self, int *p) __asm__("FUN_0836402c");

void f0836402c(char *self, int *p)
{
    char *o = *(char **)(self + 0x27c);
    int sel = *(int *)(o + 0xa5c);
    char *s = o + 68;
    if (*(int *)(s + 0xbc + 44) && *(int *)(s + 0xbc + 48) && !*(int *)(s + 40)) {
        int k = *p;
        sel = x08346cd0(o, &k);
        if (sel != -1)
            { register char *b __asm__("r0") = *(char **)(self + 0x27c); *(int *)(b + 0x87c) = sel; }
    }
    if (sel != -1) {
        char *o1 = *(char **)(self + 0x27c);
        int a = *p;
        if (x083466fc(o1, &sel, &a)) {
            Q0836402c q;
            q.a = 0;
            q.b = *p;
            register char *o2 __asm__("r2") = *(char **)(self + 0x27c);
            char *t = o2 + 0x90c;
            int x = *(int *)(o2 + 0xcc);
            int y = h08347cec(o2, &q);
            g0834d40c(t, &q, &x, &y);
        }
    }
}
