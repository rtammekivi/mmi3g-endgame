/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#define HB_V(n) virtual void v##n()
struct hb_msg;

struct hb_dev {
    HB_V(0); HB_V(1); HB_V(2); HB_V(3); HB_V(4); HB_V(5); HB_V(6); HB_V(7); HB_V(8); HB_V(9);
    HB_V(10); HB_V(11); HB_V(12); HB_V(13); HB_V(14); HB_V(15); HB_V(16); HB_V(17); HB_V(18); HB_V(19);
    HB_V(20); HB_V(21); HB_V(22); HB_V(23); HB_V(24);
    virtual int read(void *buf, void *len, int flags);
};

struct hb_conn {
    char x0[24];
    hb_msg *msg;
    hb_dev *dev;

    int Raw(void *dst, unsigned *n) __asm__("FUN_082480c0");
};

struct hb_req {
    void *vt;
    unsigned len;
    int x8;

    hb_req();
    ~hb_req();
    int Write(hb_msg *m) __asm__("FUN_08283e80");
};

struct hb_rsp {
    void *vt;
    int status;
    unsigned len;
    char x12[12];

    hb_rsp();
    ~hb_rsp();
    int Read(hb_msg *m) __asm__("FUN_08284a20");
};

__asm__(".set _ZN6hb_reqC1Ev, FUN_08283e00");
__asm__(".set _ZN6hb_reqD1Ev, FUN_08283e40");
__asm__(".set _ZN6hb_rspC1Ev, FUN_082848e0");
__asm__(".set _ZN6hb_rspD1Ev, FUN_08284940");

int hb_conn_call(hb_conn *c) __asm__("FUN_08247600");

int hb_conn::Raw(void *dst, unsigned *const n)
{
    hb_req req;
    hb_rsp rsp;
    req.len = *n;
    req.Write(msg);
    int r = hb_conn_call(this);
    if (__builtin_expect(r < 0, 1))
        return r;
    rsp.Read(msg);
    *n = rsp.len;
    if (rsp.len)
        dev->read(dst, n, 0);
    return rsp.status;
}
