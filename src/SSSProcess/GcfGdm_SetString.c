/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);
char *StarRec_PAL_strcpy(char *d, const char *s);

int GcfGdm_SetString(char **dst, const char *src) __asm__("FUN_0804d948");

int GcfGdm_SetString(char **dst, const char *src)
{
    int ret = 0;
    char *p;

    if (dst == 0) {
        ret = 1;
    } else if (src != 0 && *src != 0) {
        p = internStarRec_PAL_malloc(StarRec_PAL_strlen(src) + 1);
        if (p == 0) {
            ret = 1;
        } else {
            StarRec_PAL_strcpy(p, src);
            if (*dst != 0) {
                internStarRec_PAL_free(*dst);
                *dst = 0;
            }
            *dst = p;
        }
    }
    return ret;
}
