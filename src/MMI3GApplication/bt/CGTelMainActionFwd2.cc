/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileMainAction[] __asm__("s_0950bb94");

typedef void (*VFnUC)(char *p, unsigned char v);

void fwdUC(char *self, const unsigned char &v) __asm__("FUN_0841806c");

void fwdUC(char *self, const unsigned char &v)
{
    char *p = *(char **)(self + 16);
    if (p == 0)
        hbAssertFailed(0x35a, fileMainAction);
    else
        (*(VFnUC *)(*(char **)p + 124 + 20))(p, v);
}
