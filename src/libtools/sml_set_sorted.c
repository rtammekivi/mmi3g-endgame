typedef struct SML {
    void *scf;
    int sorted_cnt;
    char **fields;
    unsigned cap;
    char **sorted;
    char *buf;
    unsigned bufcap;
    int mode;
} SML;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern const char s_space[] __asm__("s_0003e9dc") __attribute__((visibility("hidden")));
extern const char s_sort[] __asm__("s_0003e9d4") __attribute__((visibility("hidden")));
extern unsigned StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern void *internStarRec_PAL_malloc(unsigned n);
extern void *internStarRec_PAL_realloc(void *p, unsigned n);
extern void internStarRec_PAL_free(void *p);
extern int StarRecSML_WriteDataLine(SML *h);
extern int StarRecSCF_SetKeyInfo(void *scf, const char *key, const char *value);

int StarRecSML_SetSortedColumns(SML *h, char **names, int n)
{
    int rc = 0;
    char *buf = 0;
    int i = 0;
    unsigned cap = 0;
    unsigned len = 0;
    unsigned size;
    unsigned sl;
    int r;

    if (h == 0 || names == 0)
        rc = 2;
    else if (n <= 0)
        rc = 4;
    else {
        while (rc == 0 && i < n) {
            sl = StarRec_PAL_strlen(names[i]) + 2;
            if (i == 0) {
                size = n * sl;
                buf = internStarRec_PAL_malloc(size);
                if (buf == 0)
                    rc = 7;
                else {
                    cap = size;
                    *buf = 0;
                }
            } else if (len + sl > cap) {
                cap *= 2;
                if (internStarRec_PAL_realloc(buf, cap) == 0) {
                    rc = 7;
                    internStarRec_PAL_free(buf);
                    buf = 0;
                    StarRecSML_WriteDataLine(h);
                }
            }
            if (rc == 0) {
                if (StarRec_PAL_strcat(buf, names[i]) == 0)
                    rc = 4;
                else {
                    len += sl;
                    if (n != i + 1 && StarRec_PAL_strcat(buf, s_space) == 0)
                        rc = 4;
                }
                i++;
            }
        }
        if (buf != 0) {
            r = StarRecSCF_SetKeyInfo(h->scf, s_sort, buf);
            if (r != 0)
                rc = sml_err(r);
        }
    }
    if (buf != 0)
        internStarRec_PAL_free(buf);
    return rc;
}
