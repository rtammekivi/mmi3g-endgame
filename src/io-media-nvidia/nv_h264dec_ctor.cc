/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char s_cnvh264dec[] __asm__("s_082b2a7c");

struct CNvThread {
    CNvThread(const char *name, int prio, int stack);
    virtual ~CNvThread();
    virtual void Start(int arg);
    virtual void Join();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual int Run();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    int d[15];
};

struct hc_Event {
    int d[2];
    hc_Event(int manual, int state);
    ~hc_Event();
};

struct hc_QListener {
    virtual ~hc_QListener() {}
    virtual void NotEmpty(void *q) = 0;
    virtual void NotFull(void *q) = 0;
};

template <class T> struct hc_Queue {
    T *buf;
    int d[11];
    hc_Queue(unsigned n);
    hc_Queue(hc_QListener *l, unsigned n);
    ~hc_Queue();
    int Get(T *out, int timeout);
};

struct h264_msg {
    int type;
    int done;
    char *buf;
    int len;
};

struct INvH264dec {
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int f7() = 0;
    virtual int f8() = 0;
    virtual int f9() = 0;
    virtual int f10() = 0;
    virtual int f11() = 0;
    virtual int f12() = 0;
    virtual int f13() = 0;
    virtual ~INvH264dec() {}
};

struct HdDec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void Release();
};

struct CNvH264dec : INvH264dec, CNvThread, hc_QListener {
    CNvH264dec();
    int f0();
    int f1();
    int f2();
    int f3();
    int f4();
    int f5();
    int f6();
    int f7();
    int f8();
    int f9();
    int f10();
    int f11();
    int f12();
    int f13();
    ~CNvH264dec();
    void NotEmpty(void *q);
    void NotFull(void *q);
    int Run();
    void *owner;
    HdDec *dec;
    hc_Event event;
    hc_Queue<char *> *freeq;
    hc_Queue<h264_msg> msgq;
    int params[11];
    int flushing;
};

__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread4JoinEv, FUN_081680e0");
__asm__(".set _ZN8hc_EventC1Eii, FUN_081658c0");
__asm__(".set _ZN8hc_EventD1Ev, FUN_081659a0");
__asm__(".set _ZN8hc_QueueIPcEC1EP12hc_QListenerj, FUN_0812b7a0");
__asm__(".set _ZN8hc_QueueIPcED1Ev, FUN_0812b900");
__asm__(".set _ZN8hc_QueueIPcE3GetEPS0_i, FUN_0812b1c0");
__asm__(".set _ZN8hc_QueueI8h264_msgEC1Ej, FUN_0812b4e0");
__asm__(".set _ZN8hc_QueueI8h264_msgED1Ev, FUN_0812b660");
__asm__(".set _ZN8hc_QueueI8h264_msgE3GetEPS0_i, FUN_0812b380");
__asm__(".set _ZTV10INvH264dec, 0x082b2ae0");
__asm__(".set _ZTV12hc_QListener, 0x082b2ac8");
__asm__(".set _ZTV10CNvH264dec, 0x082b29cc");
__asm__(".global FUN_08129d80\n.set FUN_08129d80, _Z14nv_h264dec_newv");
__asm__(".global FUN_0812a020\n.set FUN_0812a020, _ZN10CNvH264decC1Ev");
__asm__(".global FUN_0812a1e0\n.set FUN_0812a1e0, _ZN10CNvH264decD2Ev");
__asm__(".global FUN_0812a460\n.set FUN_0812a460, _ZN10CNvH264decD1Ev");
__asm__(".global FUN_0812a6e0\n.set FUN_0812a6e0, _ZN10CNvH264decD0Ev");

INvH264dec *nv_h264dec_new()
{
    return new CNvH264dec;
}

CNvH264dec::CNvH264dec() : CNvThread(s_cnvh264dec, 0, 0), owner(0), dec(0), event(0, 0), msgq(5)
{
    flushing = 0;
    freeq = new hc_Queue<char *>(this, 4);
}

CNvH264dec::~CNvH264dec()
{
    CNvThread::Join();
    if (dec)
        dec->Release();
    char *b;
    while (freeq->Get(&b, 0)) {
        if (b)
            delete[] b;
    }
    h264_msg m;
    while (msgq.Get(&m, 0)) {
        if (m.type == 0 && m.buf)
            delete[] m.buf;
    }
    delete freeq;
}
