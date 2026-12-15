/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **value, int *len);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int GcfGdm_SetString(char **dst, const char *src) __asm__("FUN_0804d948");

extern const char str_initData[] __asm__("s_0811bff0");

int GcfGdm_GetInitPath(char **dst, void *cfg, const char *key) __asm__("FUN_0804da60");

int GcfGdm_GetInitPath(char **dst, void *cfg, const char *key)
{
    int ret = 0;
    const char *value = 0;
    int len = 0;
    int err;
    char *p;
    unsigned char *last;

    if (dst == 0 || cfg == 0 || key == 0) {
        ret = 1;
    } else {
        err = ConfigMgr_GetValueStringElem(cfg, str_initData, key, 0, &value, &len);
        if (err == 0 && len != 0) {
            p = internStarRec_PAL_malloc(len + 1);
            if (p != 0) {
                StarRec_PAL_strncpy(p, value, len);
                p[len] = 0;
                if (GcfGdm_SetString(dst, p) != 0)
                    ret = 1;
                last = (unsigned char *)*dst + len - 1;
                if (*last == '/' || *last == '\\')
                    *last = err;
                internStarRec_PAL_free(p);
            } else {
                ret = 1;
            }
        }
    }
    return ret;
}
