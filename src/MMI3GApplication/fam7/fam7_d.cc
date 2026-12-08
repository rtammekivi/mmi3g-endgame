/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int h0809e138(char *, int) __asm__("FUN_0809e138");
void g0809e5c4(int) __asm__("FUN_0809e5c4");

void f084e6510(char *self, char *a) __asm__("FUN_084e6510");
void f084e6510(char *self, char *a)
{
    if (a) {
        (*(void (**)(char *, unsigned short))(*(char **)self + 76))(self, *(unsigned short *)(a + 4));
        g0809e5c4(h0809e138(a + 12, 0));
    }
}

void f084e6aa4(char *self, char *a) __asm__("FUN_084e6aa4");
void f084e6aa4(char *self, char *a)
{
    if (a) {
        (*(void (**)(char *, unsigned short))(*(char **)self + 76))(self, *(unsigned short *)(a + 4));
        g0809e5c4(h0809e138(a + 12, 0));
        g0809e5c4(h0809e138(a + 12, 1));
    }
}

void f084e7e8c(char *self, char *a) __asm__("FUN_084e7e8c");
void f084e7e8c(char *self, char *a)
{
    if (a) {
        (*(void (**)(char *, unsigned short))(*(char **)self + 76))(self, *(unsigned short *)(a + 4));
        g0809e5c4(h0809e138(a + 12, 0));
        g0809e5c4(h0809e138(a + 12, 1));
        g0809e5c4(h0809e138(a + 12, 2));
        g0809e5c4(h0809e138(a + 12, 3));
    }
}
