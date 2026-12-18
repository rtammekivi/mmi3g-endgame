struct ident_rec {
    int key;
    int n;
    void *data;
};

extern int ident_mutex __asm__("d_00081de4") __attribute__((visibility("hidden")));
extern int ident_count __asm__("d_00081dec") __attribute__((visibility("hidden")));
extern struct ident_rec ident_tab[] __asm__("d_0009247c") __attribute__((visibility("hidden")));

extern int StarRec_PAL_MutexInit(int *m);
extern int StarRec_PAL_MutexWait(int m);
extern int StarRec_PAL_MutexSignal(int m);
extern int StarRec_PAL_MutexDeInit(int *m);
extern void internStarRec_PAL_free(void *p);

void ident_free(int id)
{
    struct ident_rec *r;
    int i;

    if (ident_mutex == 0 && StarRec_PAL_MutexInit(&ident_mutex) != 0)
        ident_mutex = 0;
    StarRec_PAL_MutexWait(ident_mutex);
    r = &ident_tab[id];
    internStarRec_PAL_free(r->data);
    r->key = 0;
    r->n = 0;
    r->data = 0;
    for (i = 0; i < ident_count; i++)
        if (ident_tab[i].key != 0)
            break;
    if (i == ident_count) {
        if (ident_mutex != 0)
            StarRec_PAL_MutexDeInit(&ident_mutex);
    } else if (ident_mutex != 0)
        StarRec_PAL_MutexSignal(ident_mutex);
}
