/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");

extern const char s_hashHash[] __asm__("d_082c6db0");
extern const char s_hashStar[] __asm__("d_082c6db0+4");
extern const char s_starStar[] __asm__("d_082c6db0+8");
extern const char s_hash[] __asm__("d_082c6db0+12");
extern const char s_star[] __asm__("d_082c6db0+16");

int MergePlugin_SplitNumber(const char *s, char *a, unsigned int na, char *b, unsigned int nb) __asm__("FUN_080a88d0");

int MergePlugin_SplitNumber(const char *s, char *a, unsigned int na, char *b, unsigned int nb)
{
    int ret = 1;
    int found;
    unsigned int i;
    unsigned int k;
    int done = 0;
    int split = 0;
    int cont = 1;
    const char *p;
    unsigned int skip = 0;
    unsigned int len;
    const char *q;

    if (((s != 0) & (na != 0)) && ((a != 0) & (nb != 0)) && b != 0) {
        k = 0;
        p = s;
        while ((s[k] != 0) & (cont == 1)) {
            p = s + k;
            if (s[k] != ' ')
                cont = 0;
            k++;
        }
        *a = 0;
        *b = 0;
        if (StarRec_PAL_strncmp(p, s_hashHash, StarRec_PAL_strlen(s_hashHash)) == 0) {
            found = 1;
            skip = 2;
        } else if (StarRec_PAL_strncmp(p, s_hashStar, StarRec_PAL_strlen(s_hashStar)) == 0) {
            found = 1;
            skip = 2;
        } else if (StarRec_PAL_strncmp(p, s_starStar, StarRec_PAL_strlen(s_starStar)) == 0) {
            found = 1;
            skip = 2;
        } else if (StarRec_PAL_strncmp(p, s_hash, StarRec_PAL_strlen(s_hash)) == 0) {
            found = 1;
            skip = 1;
        } else if (StarRec_PAL_strncmp(p, s_star, StarRec_PAL_strlen(s_star)) == 0) {
            found = 1;
            skip = 1;
        } else
            found = 0;
        len = StarRec_PAL_strlen(p);
        if (found == 1) {
            if (len > skip) {
                for (i = skip; i < len; i++) {
                    if (p[i] == '#') {
                        q = p + i;
                        if (nb >= StarRec_PAL_strlen(q)) {
                            StarRec_PAL_strcpy(b, q + 1);
                            done = 1;
                        } else
                            ret = 0;
                        if (na >= i + 2) {
                            StarRec_PAL_strncpy(a, p, i + 1);
                            a[i + 1] = 0;
                            done = 1;
                        } else
                            ret = 0;
                        i = len;
                    }
                }
                split = done;
            } else
                ret = 0;
        }
        if ((split == 0) & (ret == 1)) {
            if (len > nb)
                ret = 0;
            else {
                StarRec_PAL_strcpy(b, p);
                ret = 1;
            }
        }
    } else
        ret = 0;
    return ret;
}
