/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#define FM_ADJ(p, o) ((p) + *(int *)(*(char **)(p) - (o)))

struct FmLock {
    int d[2];
};

struct FmRefCount {
    void *vptr;
    int x4;
    char mutex[8];
    int refs;
};

void fm_lock_ctor(FmLock *l, void *m) __asm__("FUN_08165640");
void fm_lock_dtor(FmLock *l) __asm__("FUN_08165740");

int fm_rc_unused(FmRefCount *rc) __asm__("FUN_0817fa60");
int fm_rc_unused(FmRefCount *rc)
{
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = rc->refs == 0;
    fm_lock_dtor(&l);
    return r;
}

int fm_th_rc_unused(char *p)
{
    return fm_rc_unused((FmRefCount *)FM_ADJ(p, 20));
}

int fm_rc_refs(FmRefCount *rc) __asm__("FUN_0817fac0");
int fm_rc_refs(FmRefCount *rc)
{
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = rc->refs;
    fm_lock_dtor(&l);
    return r;
}

int fm_th_rc_refs(char *p)
{
    return fm_rc_refs((FmRefCount *)FM_ADJ(p, 24));
}
