/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char o0861cad0[] __asm__("d_09ce365c");
void g0861cad0(char *, int) __asm__("FUN_08076648");
void f0861cad0(int a) __asm__("FUN_0861cad0");
void f0861cad0(int a)
{
    g0861cad0(o0861cad0, a);
}

extern char o08623880[] __asm__("d_09cf58b0");
void g08623880(char *, int) __asm__("FUN_080765f8");
void f08623880(int a) __asm__("FUN_08623880");
void f08623880(int a)
{
    g08623880(o08623880, a);
}

extern const char s086232e4[] __asm__("s_095a86dc");
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
void f086232e4() __asm__("FUN_086232e4");
void f086232e4()
{
    hbAssertFailed(240, s086232e4);
}
