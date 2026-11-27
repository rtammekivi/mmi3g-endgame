/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FmLock {
    int d[2];
};

struct FmRefCount {
    void *vptr;
    int x4;
    char mutex[8];
    int refs;
};

struct FmRefBuf {
    char pad[44];
    FmRefCount rc;
};

void fm_lock_ctor(FmLock *l, void *m) __asm__("FUN_08165640");
void fm_lock_dtor(FmLock *l) __asm__("FUN_08165740");

int fm_refbuf_add_ref(FmRefBuf *p) __asm__("FUN_0817f2c0");
int fm_refbuf_add_ref(FmRefBuf *p)
{
    FmRefCount *rc = &p->rc;
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = ++rc->refs;
    fm_lock_dtor(&l);
    return r;
}
