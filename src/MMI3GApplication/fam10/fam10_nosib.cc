/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern char vt085fc0ec[] __asm__("d_0959b4f4");
extern const char s085fc0ec[] __asm__("s_0959b544");
int a085fc0ec(char *) __asm__("FUN_0808001c");
int b085fc0ec(char *) __asm__("FUN_08082e10");
void c085fc0ec(char *) __asm__("FUN_0807ff4c");
void d085fc0ec(char *) __asm__("FUN_08c78280");
void e085fc0ec(char *) __asm__("FUN_0807e414");
void f085fc0ec(char *self) __asm__("FUN_085fc0ec");
void f085fc0ec(char *self)
{
    *(char **)self = vt085fc0ec;
    char *x = self + 44;
    if (!a085fc0ec(x) && b085fc0ec(x) > 2)
        hbAssertFailed(49, s085fc0ec);
    c085fc0ec(x);
    d085fc0ec(self);
}
