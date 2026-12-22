/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int StarRec_PAL_strcmp(const char *a, const char *b);
int DsrParam_ParseContinuous(const char *text) __asm__("FUN_080aa388");

extern char s_0815ea68[], s_0815ea6c[];

int DsrParam_ParseContinuous(const char *text)
{
    if (StarRec_PAL_strcmp(text, s_0815ea6c) == 0)
        return 2;
    if (StarRec_PAL_strcmp(text, s_0815ea68) == 0)
        return 0;
    return -1;
}
