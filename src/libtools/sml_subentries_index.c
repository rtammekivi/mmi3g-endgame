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
extern int StarRecSCF_GetColumnDataByIndex(void *scf, int idx, char **a, int *b);
extern void *internStarRec_PAL_realloc(void *p, unsigned n);

int StarRecSML_GetColumnSubentriesByIndex(SML *h, const char *name, int idx, char ***out, unsigned *cnt, int split)
{
    int rc = 0;
    char *s = 0;
    int len = -1;
    int r;
    unsigned char *p;

    if (h == 0)
        rc = 2;
    else if ((out == 0 || name == 0) || cnt == 0)
        rc = 8;
    else {
        r = StarRecSCF_GetColumnDataByIndex(h->scf, idx, &s, &len);
        if (r == 0) {
            p = (unsigned char *)s;
            *out = h->fields;
            *cnt = 0;
            if (p != 0) {
                if (split != 0) {
                    while (*p != 0 && (*p == ' ' || *p == '\t'))
                        p++;
                    while (*p != 0) {
                        ++*cnt;
                        if (*cnt >= h->cap) {
                            h->cap *= 2;
                            h->fields = internStarRec_PAL_realloc(h->fields, h->cap * 4);
                            if (h->fields == 0)
                                rc = 7;
                            else
                                *out = h->fields;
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
