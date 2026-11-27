/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct track_info {
    char pad[20];
    char *next_path;
    char pad2[40 - 24];
    char *path;
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    char pad[20];
    char ptm_mutex[8];
    char pad2[0xbc - 28];
    struct track_info a;
};

extern "C" {
char *strdup(const char *s);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}
int nv_track_open(struct nv_track *t, int x) __asm__("FUN_08059164");

int nv_track_reopen(struct nv_track *t) __asm__("FUN_0805b650");

int nv_track_reopen(struct nv_track *t)
{
    int r;

    if (t->a.next_path == 0 && t->a.path != 0)
        t->a.next_path = strdup(t->a.path);
    pthread_mutex_lock(t->ptm_mutex);
    r = nv_track_open(t, 1);
    pthread_mutex_unlock(t->ptm_mutex);
    return r;
}
