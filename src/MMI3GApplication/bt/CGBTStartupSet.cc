/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern "C" {
int F0809d088(char *, unsigned char) __asm__("FUN_0809d088");
int F0809b520(char *, int) __asm__("FUN_0809b520");
void F0809b566(char *, int) __asm__("FUN_0809b566");
}

int startupSetA(char *self, int mode) __asm__("FUN_08f82714");
int startupSetA(char *self, int mode)
{
    int r = F0809d088(self + 0x1d8, (unsigned char)mode);
    char *q = self + 0x178;
    if (!F0809b520(q, 0) && r)
        F0809b566(q, 0);
    return r;
}

int startupSetB(char *self, int mode) __asm__("FUN_08f8298c");
int startupSetB(char *self, int mode)
{
    int r = F0809d088(self + 0x1d8, (unsigned char)mode);
    char *q = self + 0x178;
    if (!F0809b520(q, 0) && r)
        F0809b566(q, 0);
    return r;
}
