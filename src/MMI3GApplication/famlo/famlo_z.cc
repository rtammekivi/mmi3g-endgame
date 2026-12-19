/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S08208248C1EPKc=0x08208230 _ZN9S082c30d4C1EPKc=0x082c30bc _ZN9S082c312cC1EPKc=0x082c30bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */

struct S08208248 {
    S08208248(const char *s);
    int a, b, c;
};
extern const char str08208248[] __asm__("d_0943586c");
void f08208248(S08208248 *d) __asm__("FUN_08208248");
void f08208248(S08208248 *d)
{
    *d = S08208248(str08208248);
}

struct S082c30d4 {
    S082c30d4(const char *s);
    int a, b, c;
};
extern const char str082c30d4[] __asm__("d_0943586c");
void f082c30d4(S082c30d4 *d) __asm__("FUN_082c30d4");
void f082c30d4(S082c30d4 *d)
{
    *d = S082c30d4(str082c30d4);
}

struct S082c312c {
    S082c312c(const char *s);
    int a, b, c;
};
extern const char str082c312c[] __asm__("d_0943586c");
void f082c312c(S082c312c *d) __asm__("FUN_082c312c");
void f082c312c(S082c312c *d)
{
    *d = S082c312c(str082c312c);
}
