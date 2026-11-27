/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int Lock();
    virtual int Unlock();
};

struct gd_dec {
    void *vt;
    void *alloc;
    gd_sink *sink;
};

int gd_sink_lock(gd_dec *d) __asm__("FUN_081e7f60");
int gd_sink_unlock(gd_dec *d) __asm__("FUN_081e7f80");

int gd_sink_lock(gd_dec *d)
{
    return d->sink->Lock();
}

int gd_sink_unlock(gd_dec *d)
{
    return d->sink->Unlock();
}
