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
extern const char s_fmt[] __asm__("s_0003e9e0") __attribute__((visibility("hidden")));
extern const char s_column[] __asm__("s_0003e9e8") __attribute__((visibility("hidden")));
extern void *internStarRec_PAL_calloc(unsigned n, unsigned size);
extern int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern int StarRecSCF_GetKeyInfo(void *scf, const char *key, char **value, int *len);
extern int sml_script_name(SML *h, const char *name) __asm__("FUN_0001df24");

static inline int sml_column_name(SML *h, int idx)
{
    int rc = 0;
    unsigned len;
    unsigned cap;
    char *p;

    if (h == 0)
        rc = 4;
    else {
        len = 18;
        if (h->buf == 0) {
            cap = 64;
            if (len > cap)
                cap = len;
            h->buf = internStarRec_PAL_calloc(cap, 1);
            if (h->buf == 0)
                rc = 7;
            else
                h->bufcap = cap;
        } else if (len > h->bufcap) {
            p = internStarRec_PAL_realloc(h->buf, len);
            if (p == 0)
                rc = 7;
            else {
                h->bufcap = len;
                h->buf = p;
            }
        }
        if (rc == 0 && StarRec_PAL_sprintf(h->buf, s_fmt, s_column, idx) < 0)
            rc = 4;
    }
    return rc;
}

int StarRecSML_SetColumnScripts(SML *h, const char *name, int idx, char **names, int n)
{
    int rc = 0;
    char *buf = 0;
    int i = 0;
    unsigned cap = 0;
    unsigned len = 0;
    char *value = 0;
    int vlen = -1;
    unsigned size;
    unsigned sl;
    int r;

    if ((h == 0 || names == 0) || name == 0)
        rc = 2;
    else if (n <= 0)
        rc = 4;
    else {
        rc = sml_column_name(h, idx);
        if (rc == 0) {
            if (StarRecSCF_GetKeyInfo(h->scf, h->buf, &value, &vlen) != 0 || StarRec_PAL_strcmp(name, value) != 0)
                rc = 15;
            if (rc == 0)
                rc = sml_script_name(h, name);
        }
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
        if (rc == 0 && buf != 0) {
            r = StarRecSCF_SetKeyInfo(h->scf, h->buf, buf);
            if (r != 0)
                rc = sml_err(r);
        }
    }
    if (buf != 0)
        internStarRec_PAL_free(buf);
    return rc;
}
