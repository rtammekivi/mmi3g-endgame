struct ident_ent {
    int a;
    int b;
};

struct ident_rec {
    int key;
    int n;
    struct ident_ent *data;
};

extern void *ident_mutex __asm__("d_00081de4") __attribute__((visibility("hidden")));
extern struct ident_rec ident_tab[] __asm__("d_0009247c") __attribute__((visibility("hidden")));

extern int ident_err __asm__("d_00081de0") __attribute__((visibility("hidden")));
extern int ident_count __asm__("d_00081dec") __attribute__((visibility("hidden")));
extern int StarRec_PAL_MutexInit(void **m);
extern int StarRec_PAL_MutexWait(void *m);
extern int StarRec_PAL_MutexSignal(void *m);

static inline int ident_add(int id, int a, int b)
{
    struct ident_ent *e;
    int rc;

    if (id < 0 || id >= ident_count || ident_tab[id].key == 0) {
        ident_err = 1;
        rc = -1;
    } else if (ident_tab[id].n >= ident_tab[id].key) {
        ident_err = 3;
        rc = -1;
    } else {
        rc = 0;
        e = (struct ident_ent *)(ident_tab[id].n * sizeof(*e) + (int)ident_tab[id].data);
        e->a = a;
        e->b = b;
        ident_tab[id].n++;
    }
    return rc;
}

int ident_check(int id, int *list, int n)
{
    int j;
    int rc = 0;

    if (ident_mutex == 0 && StarRec_PAL_MutexInit(&ident_mutex) != 0)
        ident_mutex = 0;
    StarRec_PAL_MutexWait(ident_mutex);
    for (j = 0; j < n; j += 2) {
        int found = 0;
        int i;

        if ((list[j] >> 24) & 1) {
            for (i = 0; i < ident_tab[id].n; i++) {
                if ((list[j] & 0xffffff) == (ident_tab[id].data[i].a & 0xffffff)) {
                    found = 1;
                    break;
                }
            }
        } else {
            for (i = 0; i < ident_tab[id].n; i++) {
                struct ident_ent *d = &ident_tab[id].data[i];

                if ((list[j] & 0xffffff) == (d->a & 0xffffff)) {
                    found = 1;
                    if (list[j + 1] != d->b)
                        rc = i + 1;
                    break;
                }
            }
        }
        if (found == 0) {
            int r = ident_add(id, list[j], list[j + 1]);

            if (r != 0) {
                if (ident_mutex != 0)
                    StarRec_PAL_MutexSignal(ident_mutex);
                return r;
            }
        }
    }
    if (ident_mutex != 0)
        StarRec_PAL_MutexSignal(ident_mutex);
    return rc;
}
