/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: */
extern const char s080779e8[] __asm__("s_0807311c");
void g08059664(int a, int b, const char *s, ...) __asm__("FUN_0806b1dc");
extern "C" void abort_() __asm__("FUN_0804268c") __attribute__((noreturn));

void f08058d20(int a, int b) __asm__("FUN_0806b1b8");
void f08058d20(int a, int b)
{
    g08059664(a, 1, s080779e8, b);
    abort_();
}
