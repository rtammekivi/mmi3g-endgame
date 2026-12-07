/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char f08436f00[] __asm__("s_0951805c");
int g08436f00(char *p, char *self, int a, int b, int c, unsigned char d, unsigned short e, unsigned short g) __asm__("FUN_08451290");
int fwd08436f00(char *self, int a, int b, int c, unsigned char d, unsigned short e, unsigned short g) __asm__("FUN_08436f00");

int fwd08436f00(char *self, int a, int b, int c, unsigned char d, unsigned short e, unsigned short g)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g08436f00(p, self, a, b, c, d, e, g);
    hbAssertFailed(345, f08436f00);
    return 0;
}
