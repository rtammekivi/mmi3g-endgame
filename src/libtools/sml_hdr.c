typedef struct SML {
    void *scf;
    int sorted_cnt;
    void *p8;
    int f12;
    void **sorted;
    int w20, w24;
    int mode;
} SML;

extern int sml_err(int rc) __asm__("FUN_0001ddec") __attribute__((const));
extern int StarRecSCF_SetHeaderInformation(void *scf, const char *s, int a, int b, void *c, void *d, void *e);
extern unsigned StarRec_PAL_strlen(const char *s);

extern const char sml_str[] __asm__("s_0003e9cc") __attribute__((visibility("hidden")));

extern int StarRecSCF_GetHeaderInformation(void *scf, void *a, void *b, void *c, void *d, void *e, void *f);

int StarRecSML_GetHeaderInformation(SML *h, void *a, void *b, void *c, void *d, void *e)
{
    int x;
    int rc;
    if (h != 0 && a != 0 && b != 0 && c != 0 && d != 0 && e != 0) {
        int r = StarRecSCF_GetHeaderInformation(h->scf, &x, a, b, c, d, e);
        rc = sml_err(r);
    } else
        rc = 2;
    return rc;
}

int StarRecSML_SetHeaderInformation(SML *h, void *a, void *b, void *c)
{
    int rc = 0;
    int r;
    if (h == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 3;
    else {
        r = StarRecSCF_SetHeaderInformation(h->scf, sml_str, 1, 0, a, b, c);
        if (r != 0)
            rc = sml_err(r);
    }
    return rc;
}

int StarRecSML_Set11HeaderInformation(SML *h, void *a, const char *b, const char *c)
{
    int rc = 0;
    int r;
    unsigned n;
    int m;
    if (h == 0)
        rc = 2;
    else if ((m = h->mode) != 1)
        rc = 3;
    else {
        n = StarRec_PAL_strlen(b);
        if (n <= m)
            rc = 6;
        else if ((c == 0 || *c == 0) && n <= 3)
            rc = 6;
        if (rc == 0) {
            r = StarRecSCF_SetHeaderInformation(h->scf, sml_str, 1, 0, a, (void *)b, (void *)c);
            if (r != 0)
                rc = sml_err(r);
        }
    }
    return rc;
}
