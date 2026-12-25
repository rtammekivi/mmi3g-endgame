/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct HdOwner;

struct HdDec {
    virtual void start();
    virtual int set_param(int i, int v);
    virtual int set_prop(int id, int v);
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual int attach(HdOwner *o);
    virtual void f13();
    virtual void f14();
    virtual void release();
};

struct H264Dec {
    char pad0[72];
    HdOwner *owner;
    HdDec *dec;
    char pad50[0x8c - 0x50];
    int params[11];
    int SetParam(int i, int v) __asm__("FUN_0812ad20");
};

HdDec *h264_create(void) __asm__("FUN_081cd3c0");
HdDec *h264_create2(void) __asm__("FUN_081db3c0");

int H264Dec::SetParam(int i, int v)
{
    int created = 0;

    if (i <= 10) {
        if (i == 0) {
            if (v == 2 && params[0] != 2) {
                if (dec)
                    dec->release();
                dec = h264_create2();
                if (dec)
                    dec->attach(owner);
                created = 1;
            } else if (params[0] == 2) {
                if (dec)
                    dec->release();
                dec = h264_create();
                if (dec)
                    dec->attach(owner);
                created = 1;
            }
        }
        params[i] = v;
        if (dec) {
            if (created) {
                for (int j = 0; j <= 10; j++)
                    dec->set_param(j, params[j]);
            } else
                dec->set_param(i, v);
            return 0;
        }
    }
    return 0x8000000a;
}
