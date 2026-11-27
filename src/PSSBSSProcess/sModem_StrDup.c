/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

char *sModem_StrDup(const char *s) __asm__("FUN_08165cb0");

char *sModem_StrDup(const char *s)
{
    char *d = internStarRec_PAL_malloc(StarRec_PAL_strlen(s) + 1);

    if (d != 0 && StarRec_PAL_sprintf(d, s) < 0) {
        internStarRec_PAL_free(d);
        d = 0;
    }
    return d;
}
