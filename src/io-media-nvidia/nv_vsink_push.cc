/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVsItem {
    virtual int addref() = 0;
    virtual int release() = 0;
};

struct NvVsink {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void kick() = 0;
    int push(NvVsItem *item) __asm__("FUN_080e1280");
};

struct NvVsQueue;

bool nv_vs_queue_put(NvVsQueue *q, NvVsItem *const &item, int timeout) __asm__("FUN_080e2240");

int NvVsink:: push(NvVsItem *item)
{
    item->addref();
    if (nv_vs_queue_put((NvVsQueue *)((char *)this + 120), item, 0)) {
        kick();
        return 0;
    }
    item->release();
    return 0x80000012;
}
