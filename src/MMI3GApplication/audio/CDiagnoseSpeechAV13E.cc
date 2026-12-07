/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void a08630500(char *s) __asm__("FUN_08630500");
int k0860c630(char *self) __asm__("FUN_0860c630");
char *g08681224() __asm__("FUN_08681224");
int h08676a30(char *p) __asm__("FUN_08676a30");
void u0862fa84(char *s, const int &v) __asm__("FUN_0862fa84");
void f0860c6bc(char *self) __asm__("FUN_0860c6bc");

void f0860c6bc(char *self)
{
    char *s = self + 40;
    int v = 0;
    a08630500(s);
    int k = k0860c630(self);
    int y = h08676a30(g08681224());
    if (y == 0) {
        if (k != 0)
            goto done;
    }
    v = 1;
done:
    u0862fa84(s, (int)v);
}
