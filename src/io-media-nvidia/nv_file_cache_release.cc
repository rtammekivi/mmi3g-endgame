/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_RefBase {
    virtual void f0();
    int refs;
};

struct V0 { virtual void v(); };
struct V1 { virtual void v(); };
struct V2 { virtual void v(); };
struct V3 { virtual void v(); };
struct V4 { virtual void v(); };
struct V5 { virtual void v(); };
struct V6 { virtual void v(); };
struct V7 { virtual void v(); };
struct V8 { virtual void v(); };
struct V9 { virtual void v(); };
struct V10 { virtual void v(); };
struct V11 { virtual void v(); };
struct V12 { virtual void v(); };
struct V13 { virtual void v(); };
struct V14 { virtual void v(); };
struct V15 { virtual void v(); };
struct V16 { virtual void v(); };
struct V17 { virtual void v(); };
struct V18 { virtual void v(); };
struct V19 { virtual void v(); };
struct V20 { virtual void v(); };
struct V21 { virtual void v(); };
struct V22 { virtual void v(); };
struct V23 { virtual void v(); };
struct V24 { virtual void v(); };
struct V25 { virtual void v(); };
struct V26 { virtual void v(); };
struct V27 { virtual void v(); };
struct V28 { virtual void v(); };
struct V29 { virtual void v(); };
struct V30 { virtual void v(); };
struct V31 { virtual void v(); };
struct V32 { virtual void v(); };
struct V33 { virtual void v(); };

struct hc_Obj : virtual V0, virtual V1, virtual V2, virtual V3, virtual V4, virtual V5,
                virtual V6, virtual V7, virtual V8, virtual V9, virtual V10, virtual V11,
                virtual V12, virtual V13, virtual V14, virtual V15, virtual V16, virtual V17,
                virtual V18, virtual V19, virtual V20, virtual V21, virtual V22, virtual V23,
                virtual V24, virtual V25, virtual V26, virtual V27, virtual V28, virtual V29,
                virtual V30, virtual V31, virtual V32, virtual V33, virtual hc_RefBase {
    virtual void m0();
    virtual void m1();
    virtual void destroy();
    int release() __asm__("hc_release_aea0");
};

int hc_Obj::release()
{
    int n = --refs;
    if (n == 0)
        destroy();
    return n;
}
