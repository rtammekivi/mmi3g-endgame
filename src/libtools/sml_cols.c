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
extern int StarRec_PAL_strcmp(const char *a, const char *b);

int StarRecSML_ColumnIsSorted(SML *h, const char *name, int *out)
{
    int rc = 0;
    int i = 0;
    int found = 0;
    if ((h == 0 || name == 0) || out == 0)
        rc = 2;
    else if (h->mode == 1)
        rc = 3;
    else if (h->mode == 2) {
        if (h->sorted != 0 && h->sorted_cnt > 0) {
            do {
                if (StarRec_PAL_strcmp(name, h->sorted[i]) == 0)
                    found = 1;
                i++;
            } while ((found == 0) & (h->sorted_cnt > i));
        }
    } else
        rc = 3;
    if (out != 0)
        *out = found;
    return rc;
}

int StarRecSML_GetSortedColumns(SML *h, void **a, int *b)
{
    int rc = 0;
    if ((h == 0 || a == 0) || b == 0)
        rc = 2;
    else if (h->mode == 2) {
        *a = h->sorted;
        *b = h->sorted_cnt;
    } else
        rc = 3;
    return rc;
}
