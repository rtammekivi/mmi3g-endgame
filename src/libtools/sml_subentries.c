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
extern int StarRecSCF_GetColumnDataByName(void *scf, const char *name, char **a, int *b);
extern void *internStarRec_PAL_realloc(void *p, unsigned n);
extern int StarRec_PAL_strcmp(const char *a, const char *b);

int StarRecSML_GetColumnSubentries(SML *h, const char *name, char ***out, unsigned *cnt)
{
    int rc = 0;
    char *s = 0;
    int len = -1;
    int split = 0;
    int r;
    unsigned n;
    char **fields;
    unsigned char *p;

    if (h == 0)
        rc = 2;
    else if ((out == 0 || name == 0) || cnt == 0)
        rc = 8;
    else {
        r = StarRecSCF_GetColumnDataByName(h->scf, name, &s, &len);
        if (r == 0) {
            p = (unsigned char *)s;
            *out = h->fields;
            *cnt = 0;
            if (p != 0) {
                if (StarRec_PAL_strcmp("Pho", name) == 0)
                    split = 1;
                else if (StarRec_PAL_strcmp("Pseudo", name) == 0)
                    split = 1;
                if (split == 1) {
                    while (*p != 0 && (*p == ' ' || *p == '\t'))
                        p++;
                    while (*p != 0) {
                        ++*cnt;
                        if (*cnt >= h->cap) {
                            n = h->cap * 2;
                            fields = internStarRec_PAL_realloc(h->fields, n * 4);
                            if (fields == 0)
                                rc = 7;
                            else {
                                h->fields = fields;
                                h->cap = n;
                                *out = fields;
                            }
                        }
                        if (rc == 0) {
                            (*out)[*cnt - 1] = (char *)p;
                            while (*p != 0 && *p != ' ' && *p != '\t')
                                p++;
                            if (*p != 0) {
                                *p = 0;
                                p++;
                                while (*p == ' ' || *p == '\t')
                                    p++;
                            }
                        }
                    }
                } else if (*p != 0) {
                    **out = (char *)p;
                    *cnt = 1;
                }
            }
        } else
            rc = sml_err(r);
    }
    return rc;
}
