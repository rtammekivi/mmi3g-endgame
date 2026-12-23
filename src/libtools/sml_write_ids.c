typedef struct SelectedID {
    int key;
    int id;
} SelectedID;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int s);
extern void internStarRec_PAL_free(void *p);
extern int ident_get(int tab, const char *name, int *b, int *id);
extern int ident_str2key(const char *name, int id);
extern int ident_write(void *io, SelectedID *p, int n);
extern int write_i4(void *io, int *v);

int write_selected_IDs(void *io, int tab, const char **names)
{
    int n = 0;
    int i, zero, id;
    SelectedID *p;
    int k = 0;
    if (names == 0 || *names == 0)
        return -1;
    while (names[k] != 0)
        k++;
    p = internStarRec_PAL_calloc(8, k);
    if (p == 0)
        return -1;
    while (*names != 0) {
        if (ident_get(tab, *names, &p[n].id, &id) == 0) {
            p[n].key = ident_str2key(*names, id);
            n++;
        }
        names++;
    }
    if (ident_write(io, p, n) < 0) {
        internStarRec_PAL_free(p);
        return -1;
    }
    zero = 0;
    if (write_i4(io, &zero) != 1) {
        internStarRec_PAL_free(p);
        return -1;
    }
    internStarRec_PAL_free(p);
    return 0;
}
