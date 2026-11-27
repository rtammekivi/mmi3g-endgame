/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *Sms_StrToUpper(char *s) __asm__("FUN_0815aa8c");

char *Sms_StrToUpper(char *s)
{
    char *p = s;

    if (s != 0) {
        while (*p != 0) {
            if ((unsigned char)(*p - 'a') <= 25)
                *p -= 32;
            p++;
        }
    }
    return s;
}
