/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvEvent {
    CNvEvent(int manual, int state);
    ~CNvEvent();
    int Wait(int timeout);
    int d[2];
};
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvEvent4WaitEi, FUN_08165a00");

struct vip_lock {
    int d[2];
    vip_lock(void *m);
    ~vip_lock();
};
__asm__(".set _ZN8vip_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8vip_lockD1Ev, FUN_08165740");

struct vip_req {
    int mutex[2];
    int pending;
    CNvEvent *done;
    int a;
    int b;
};

struct vip_dev {
    char pad[252];
    vip_req req;
};

int nv_vip_set(vip_dev *dev, int a, int b) __asm__("FUN_0809fa60");
int nv_vip_set(vip_dev *dev, int a, int b)
{
    CNvEvent ev(0, 0);
    {
        vip_req *r = &dev->req;
        vip_lock l(r);
        r->done = &ev;
        r->a = a;
        r->b = b;
        r->pending = 1;
    }
    ev.Wait(-1);
    return 0;
}
