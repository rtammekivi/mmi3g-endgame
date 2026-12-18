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

extern int StarRec_PAL_MutexInit(void **m);
extern int StarRec_PAL_MutexWait(void *m);
extern int StarRec_PAL_MutexSignal(void *m);
extern int ident_init(int key);
extern char *StarRec_PAL_strncpy(char *d, const char *s, int n);
extern int ident_str2key(char *s, int f);
extern int ident_key2chars(int key, int *out);

int ident_copy(int id)
{
    int r;
    int i;

    if (ident_mutex == 0 && StarRec_PAL_MutexInit(&ident_mutex) != 0)
        ident_mutex = 0;
    StarRec_PAL_MutexWait(ident_mutex);
    r = ident_init(ident_tab[id].key);
    if (r == -1) {
        if (ident_mutex != 0)
            StarRec_PAL_MutexSignal(ident_mutex);
        return -1;
    }
    ident_tab[r].key = ident_tab[id].key;
    ident_tab[r].n = ident_tab[id].n;
    for (i = 0; i < ident_tab[r].n; i++) {
        struct ident_ent *p = &ident_tab[id].data[i];
        struct ident_ent *q = &ident_tab[r].data[i];
        *q = *p;
    }
    if (ident_mutex != 0)
        StarRec_PAL_MutexSignal(ident_mutex);
    return r;
}

int ident_get(int id, const char *name, int *val, int *out)
{
    int found = 0;
    char buf[8];
    int key;
    int i;
    int r;

    StarRec_PAL_strncpy(buf, name, 5);
    key = ident_str2key(buf, 0);
    if (ident_mutex == 0 && StarRec_PAL_MutexInit(&ident_mutex) != 0)
        ident_mutex = 0;
    StarRec_PAL_MutexWait(ident_mutex);
    for (i = 0; i < ident_tab[id].n; i++)
        if ((ident_tab[id].data[i].a & 0xffffff) == (key & 0xffffff)) {
            found = 1;
            break;
        }
    if (found) {
        *val = ident_tab[id].data[i].b;
        ident_key2chars(ident_tab[id].data[i].a, out);
        r = 0;
    } else {
        r = -1;
        *val = 0;
        *out = 0;
    }
    if (ident_mutex != 0)
        StarRec_PAL_MutexSignal(ident_mutex);
    return r;
}

int ident_delete(int id, const char *name)
{
    int found = 0;
    char buf[8];
    int key;
    int i;

    StarRec_PAL_strncpy(buf, name, 5);
    key = ident_str2key(buf, 0);
    for (i = 0; i < ident_tab[id].n; i++)
        if ((ident_tab[id].data[i].a & 0xffffff) == (key & 0xffffff)) {
            found = 1;
            break;
        }
    if (found) {
        int last = ident_tab[id].n - 1;
        ident_tab[id].data[i].b = ident_tab[id].data[last].b;
        ident_tab[id].data[i].a = ident_tab[id].data[last].a;
        ident_tab[id].data[last].b = 0;
        ident_tab[id].data[last].a = 0;
        ident_tab[id].n--;
        return 0;
    }
    return -1;
}
