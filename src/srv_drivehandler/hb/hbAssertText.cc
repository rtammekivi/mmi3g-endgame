/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_08055810");
void hbAssertError(int error, const char *file, int line) __asm__("FUN_0805aea4");
extern const char *const assertTexts[] __asm__("d_08077bbc");

void hbAssertError(int error, const char *file, int line)
{
    hbAssertMessage(line, file, assertTexts[error]);
}
