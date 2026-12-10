extern unsigned int StarRec_PAL_strlen(const char *s);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern char *StarRec_PAL_strcpy(char *d, const char *s);

int str_dup(const char *src, char **out) __asm__("FUN_00021efc");

int str_dup(const char *src, char **out)
{
    int rc = 0x501;

    if (out != 0) {
        rc = 0;
        *out = 0;
        if (src != 0) {
            char *p = internStarRec_PAL_malloc(StarRec_PAL_strlen(src) + 1);

            *out = p;
            rc = 0x510;
            if (p != 0) {
                StarRec_PAL_strcpy(p, src);
                rc = 0;
            }
        }
    }
    return rc;
}
