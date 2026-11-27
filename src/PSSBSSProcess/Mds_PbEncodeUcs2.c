/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern char s_80[] __asm__("d_08356e69+3");
extern char s_08356e70[] __asm__("s_08356e70");

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int FUN_08048444(const char *in, char *out, int n) __asm__("FUN_08048444");

int Mds_PbEncodeUcs2(const char *in, char *out, int n) __asm__("FUN_08179758");

int Mds_PbEncodeUcs2(const char *in, char *out, int n)
{
    int r;

    if (in == 0 || out == 0)
        r = 2;
    else if (StarRec_PAL_strlen(in) == 0)
        r = 0;
    else {
        StarRec_PAL_strcpy(out, s_80);
        r = FUN_08048444(in, out + 2, n - 6);
        StarRec_PAL_strcat(out, s_08356e70);
    }
    return r;
}
