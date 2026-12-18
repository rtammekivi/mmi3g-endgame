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
extern int StarRecSCF_GetStreamPos(void *scf, void *pos);
extern int StarRecSCF_SetStreamPos(void *scf, void *pos);
extern int StarRecSCF_GetColumnDataByName(void *scf, void *name, void *a, void *b);
extern int StarRecSCF_GetColumnDataByIndex(void *scf, int idx, void *a, void *b);
extern int StarRecSCF_SetColumnDataByName(void *scf, void *name, void *a);
extern int StarRecSCF_SetColumnDataByIndex(void *scf, int idx, void *a);
extern int StarRecSCF_WriteDataLine(void *scf);
extern int StarRecSCF_SetColumnDefinition(void *scf, int idx, void *def);
extern int StarRecSCF_GetColumnDefinitionByIndex(void *scf, int idx, void *a, void *b, void *c);
extern int StarRecSCF_GetColumnDefinitionByName(void *scf, void *name, void *a, void *b);

int StarRecSML_GetStreamPos(SML *h, void *pos)
{
    int rc = 2;
    if (h != 0 && pos != 0)
        rc = sml_err(StarRecSCF_GetStreamPos(h->scf, pos));
    return rc;
}

int StarRecSML_SetStreamPos(SML *h, void *pos)
{
    int rc = 2;
    if (h != 0)
        rc = sml_err(StarRecSCF_SetStreamPos(h->scf, pos));
    return rc;
}

int StarRecSML_GetColumnDataByName(SML *h, void *name, void *a, void *b)
{
    int rc;
    if ((h != 0 && name != 0) && (a != 0 && b != 0))
        rc = sml_err(StarRecSCF_GetColumnDataByName(h->scf, name, a, b));
    else
        rc = 2;
    return rc;
}

int StarRecSML_GetColumnDataByIndex(SML *h, int idx, void *a, void *b)
{
    int rc;
    if ((h != 0 && a != 0) && b != 0)
        rc = sml_err(StarRecSCF_GetColumnDataByIndex(h->scf, idx, a, b));
    else
        rc = 2;
    return rc;
}

int StarRecSML_SetColumnDataByName(SML *h, void *name, void *a)
{
    int rc;
    if ((h != 0 && name != 0) && a != 0)
        rc = sml_err(StarRecSCF_SetColumnDataByName(h->scf, name, a));
    else
        rc = 2;
    return rc;
}

int StarRecSML_SetColumnDataByIndex(SML *h, int idx, void *a)
{
    int rc = 2;
    if (h != 0 && a != 0)
        rc = sml_err(StarRecSCF_SetColumnDataByIndex(h->scf, idx, a));
    return rc;
}

int StarRecSML_WriteDataLine(SML *h)
{
    int rc = 2;
    if (h != 0)
        rc = sml_err(StarRecSCF_WriteDataLine(h->scf));
    return rc;
}

int StarRecSML_SetColumnDefinition(SML *h, int idx, void *def)
{
    int rc = 2;
    if (h != 0 && def != 0)
        rc = sml_err(StarRecSCF_SetColumnDefinition(h->scf, idx, def));
    return rc;
}

int StarRecSML_GetColumnDefByIndex(SML *h, int idx, void *a, void *b, void *c)
{
    int rc = 0;
    int r;
    if ((h == 0 || a == 0) || (b == 0 || c == 0))
        rc = 2;
    else {
        r = StarRecSCF_GetColumnDefinitionByIndex(h->scf, idx, a, b, c);
        if (r != 0)
            rc = sml_err(r);
    }
    return rc;
}

int StarRecSML_GetColumnDefByName(SML *h, void *name, void *a, void *b)
{
    int rc;
    if ((h == 0 || name == 0) || (a == 0 || b == 0))
        rc = 2;
    else
        rc = sml_err(StarRecSCF_GetColumnDefinitionByName(h->scf, name, a, b));
    return rc;
}

int StarRecSML_GetSortedColumnCnt(SML *h, int *out)
{
    int rc = 0;
    int cnt = 0;
    if (h != 0 && out != 0) {
        if (h->mode == 2)
            cnt = h->sorted_cnt;
        else
            rc = 3;
        *out = cnt;
    } else
        rc = 2;
    return rc;
}
