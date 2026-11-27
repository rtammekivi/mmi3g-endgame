/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
char *sPhone_CreateCallName(const char *a, const char *b) __asm__("FUN_081303b8");

char *sPhone_CreateCallName(const char *a, const char *b)
{
    char *buf = 0;

    if ((a == 0 | b == 0) == 0) {
        buf = internStarRec_PAL_calloc(StarRec_PAL_strlen(a) + StarRec_PAL_strlen(b) + 1, 1);
        if (buf != 0) {
            if (StarRec_PAL_strcpy(buf, a) == 0)
                buf = 0;
            else if (StarRec_PAL_strcat(buf, b) == 0)
                buf = 0;
        }
    }
    return buf;
}
