extern void *internStarRec_PAL_malloc(unsigned int size);
extern void *internStarRec_PAL_realloc(void *p, unsigned int size);

int TE_Realloc(char **buf, int *cap, int need)
{
    char *p = *buf;
    int n;

    if (p == 0) {
        *cap = need + 4;
        p = internStarRec_PAL_malloc(need + 4);
    } else if (*cap <= need) {
        n = need * 3 / 2 + 4;
        *cap = n;
        p = internStarRec_PAL_realloc(p, n);
    }
    if (p == 0)
        return 0x510;
    *buf = p;
    return 0;
}

int TE_Realloc_Final(char **buf, unsigned int size)
{
    char *p = internStarRec_PAL_realloc(*buf, size);
    if (p == 0)
        return 0x510;
    *buf = p;
    return 0;
}
