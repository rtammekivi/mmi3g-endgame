/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Threading {
    virtual int MutexCreate(unsigned *h);
    virtual int MutexAcquire(unsigned h);
    virtual int MutexTryAcquire(unsigned h);
    virtual int MutexRelease(unsigned h);
    virtual int MutexDestroy(unsigned *h);
};

hc_Threading *hc_threading_get(void) __asm__("FUN_08162ee0");

void hc_mutex_create(unsigned *m) __asm__("FUN_0824bae0");
void hc_mutex_create(unsigned *m)
{
    unsigned h;
    hc_threading_get()->MutexCreate(&h);
    *m = h;
}

void hc_mutex_destroy(unsigned *m) __asm__("FUN_0824bb20");
void hc_mutex_destroy(unsigned *m)
{
    if (*m) {
        unsigned h = *m;
        hc_threading_get()->MutexDestroy(&h);
    }
}

void hc_mutex_acquire(unsigned *m) __asm__("FUN_0824bb60");
void hc_mutex_acquire(unsigned *m)
{
    unsigned h = *m;
    if (h)
        hc_threading_get()->MutexAcquire(h);
}

void hc_mutex_release(unsigned *m) __asm__("FUN_0824bba0");
void hc_mutex_release(unsigned *m)
{
    unsigned h = *m;
    if (h)
        hc_threading_get()->MutexRelease(h);
}
