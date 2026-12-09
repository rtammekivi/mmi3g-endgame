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
extern int StarRecSCF_GetHeaderInformation(void *scf, void *a, void *b, void *c, void *d, void *e, void *f);
extern int StarRecSCF_GetOrgDataLine(void *scf, void *a, void *b);
extern int StarRecSCF_GetSeparator(void *scf, void *a);
extern int StarRecSCF_SetSeparator(void *scf, int c);
extern int StarRecSCF_GetColumnCnt(void *scf, void *a);

int StarRecSML_GetEncoding(SML *h, void *out)
{
    int rc = 2;
    int r;
    int l0, l4, l8, l12, l16;
    if (h != 0 && out != 0) {
        r = StarRecSCF_GetHeaderInformation(h->scf, &l8, &l12, &l16, out, &l0, &l4);
        rc = sml_err(r);
    }
    return rc;
}

int StarRecSML_GetOrgDataLine(SML *h, void *a, void *b)
{
    int rc;
    if ((h != 0 && a != 0) && b != 0)
        rc = sml_err(StarRecSCF_GetOrgDataLine(h->scf, a, b));
    else
        rc = 2;
    return rc;
}

int StarRecSML_GetSeparator(SML *h, void *out)
{
    int rc;
    if (h == 0 || out == 0)
        rc = 2;
    else
        rc = sml_err(StarRecSCF_GetSeparator(h->scf, out));
    return rc;
}

int StarRecSML_SetSeparator(SML *h, unsigned char c)
{
    int rc = 2;
    if (h != 0)
        rc = sml_err(StarRecSCF_SetSeparator(h->scf, c));
    return rc;
}

int StarRecSML_GetColumnCnt(SML *h, void *out)
{
    int rc;
    if (h == 0 || out == 0)
        rc = 2;
    else
        rc = sml_err(StarRecSCF_GetColumnCnt(h->scf, out));
    return rc;
}
