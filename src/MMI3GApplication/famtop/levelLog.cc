/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
char *owner(void *self) __asm__("FUN_09374d28");
float level(void *self) __asm__("FUN_09374d78");
void dbgPrintf(char *o, int lvl, const char *fmt, ...) __asm__("FUN_08ede47c");
extern const char sab44[] __asm__("s_09a1ab44");
extern const char sbdf4[] __asm__("s_09a1bdf4");
void f09375acc(void *self) __asm__("FUN_09375acc");
void f09375acc(void *self)
{
    char *o = owner(self);
    dbgPrintf(o, 1, sab44, (int)(level(self) * 16384.0f));
}
void f0937e498(char *self) __asm__("FUN_0937e498");
void f0937e498(char *self)
{
    char *o = owner(self);
    float *v = (float *)(self + 0x3a4);
    dbgPrintf(o, 3, sbdf4, (double)*v);
    char *f = self + 0x6fc;
    float n = *(float *)(self + 0x6ec);
    char b = *f;
    *v = n;
    *f = b | 7;
}
