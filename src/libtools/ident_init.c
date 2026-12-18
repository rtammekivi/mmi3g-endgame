struct ident_rec {
    int key;
    int n;
    void *data;
};

extern void *ident_mutex __asm__("d_00081de4") __attribute__((visibility("hidden")));
extern int ident_count __asm__("d_00081dec") __attribute__((visibility("hidden")));
extern int ident_err __asm__("d_00081de0") __attribute__((visibility("hidden")));
extern struct ident_rec ident_tab[] __asm__("d_0009247c") __attribute__((visibility("hidden")));

extern int StarRec_PAL_MutexInit(void **m);
extern int StarRec_PAL_MutexWait(void *m);
extern int StarRec_PAL_MutexSignal(void *m);
extern void *StarRec_PAL_memset(void *p, int c, unsigned n);
extern void *internStarRec_PAL_calloc(unsigned n, unsigned s);

int ident_init(int n)
{
    int i;

    if (ident_mutex == 0 && StarRec_PAL_MutexInit(&ident_mutex) != 0)
        ident_mutex = 0;
    StarRec_PAL_MutexWait(ident_mutex);
    if (ident_count == 0) {
        StarRec_PAL_memset(ident_tab, 0, 0x300);
        ident_count = 64;
    }
    for (i = 0; i < ident_count; i++)
        if (ident_tab[i].key == 0)
            break;
    if (i > 63) {
        ident_err = 1;
        if (ident_mutex != 0)
            StarRec_PAL_MutexSignal(ident_mutex);
        return -1;
    }
    ident_tab[i].data = internStarRec_PAL_calloc(n, 8);
    if (ident_tab[i].data == 0) {
        ident_err = 2;
        if (ident_mutex != 0)
            StarRec_PAL_MutexSignal(ident_mutex);
        return -1;
    }
    ident_tab[i].key = n;
    ident_tab[i].n = 0;
    if (ident_mutex != 0)
        StarRec_PAL_MutexSignal(ident_mutex);
    return i;
}
