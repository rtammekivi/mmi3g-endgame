/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void g08408978(int, const char *) __asm__("FUN_08408978");

extern const char l084089bc[] __asm__("s_09506f98");
void h084190ec(int, int) __asm__("FUN_084190ec");
void f084089bc(int self, int a) __asm__("FUN_084089bc");
void f084089bc(int self, int a) { g08408978(self, l084089bc); h084190ec(self, a); }

extern const char l08408b6c[] __asm__("s_09507060");
void h08418e38(int, int) __asm__("FUN_08418e38");
void f08408b6c(int self, int a) __asm__("FUN_08408b6c");
void f08408b6c(int self, int a) { g08408978(self, l08408b6c); h08418e38(self, a); }

extern const char l08408cf4a[] __asm__("s_09507114");
extern const char l08408cf4b[] __asm__("s_0950712c");
void h0841892c(int, int *) __asm__("FUN_0841892c");
void f08408cf4(int self, int *a) __asm__("FUN_08408cf4");
void f08408cf4(int self, int *a)
{
    if (*a == 1)
        g08408978(self, l08408cf4a);
    else
        g08408978(self, l08408cf4b);
    h0841892c(self, a);
}

extern const char l08408bac1[] __asm__("s_0950706c");
extern const char l08408bac0[] __asm__("s_0950707c");
void h08418df4(int, int *) __asm__("FUN_08418df4");
void f08408bac(int self, int *a) __asm__("FUN_08408bac");
void f08408bac(int self, int *a)
{
    int k = *a;
    if (k != 0) {
        if (k == 1)
            g08408978(self, l08408bac1);
    } else
        g08408978(self, l08408bac0);
    h08418df4(self, a);
}
