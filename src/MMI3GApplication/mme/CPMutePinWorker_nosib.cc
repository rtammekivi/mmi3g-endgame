/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int mpwIsCurrent(char *) __asm__("FUN_0808001c");
int mpwState(char *) __asm__("FUN_08082e10");
void mpwThreadDtor(char *) __asm__("FUN_0807ff4c");
void mpwBaseDtor(char *) __asm__("FUN_08c78280");
extern const char mpwFile[] __asm__("s_096347a4");

void mpwDestroy(char *self) __asm__("FUN_087ed31c");
void mpwDestroy(char *self)
{
    *(int *)self = 0x0963471c;
    char *x = self + 48;
    if (!mpwIsCurrent(x) && mpwState(x) > 2)
        hbAssertFailed(46, mpwFile);
    mpwThreadDtor(x);
    mpwBaseDtor(self);
}
