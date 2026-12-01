/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN4NedlD2Ev=d_0837a8d4,_ZN4NedlD1Ev=d_0837a8e8,_ZN4NedlD0Ev=d_0837a8fc */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZdaPv=0x08045984 */
__asm__(".set _ZTV4Nedl, 0x082a4b78 - 8");
__asm__(".set _ZTV7nedl_i0, 0x082a5d08 - 8");
__asm__(".set _ZTV7nedl_i1, 0x082a5c48 - 8");
__asm__(".set _ZTV7nedl_i2, 0x082a5c20 - 8");
__asm__(".set _ZTV7nedl_i3, 0x082a5bf4 - 8");
__asm__(".set _ZTV7nedl_i4, 0x082a5bdc - 8");
__asm__(".set _ZTV14nedl_ev_thread, 0x082a5b4c");
__asm__(".set _ZN9hc_ThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8hc_QueueI8nedl_qevED1Ev, FUN_080a1c40");
__asm__(".set _ZN8hc_QueueIP9nedl_qcmdED1Ev, FUN_080a1840");
__asm__(".set _ZN8hc_QueueI9nedl_qmsgED1Ev, FUN_080a1b00");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN10nedl_rectsD1Ev, FUN_080a0b00");
__asm__(".global FUN_08097940\n.set FUN_08097940, _ZN4NedlD2Ev\n"
        ".global FUN_08097cc0\n.set FUN_08097cc0, _ZN4NedlD1Ev\n"
        ".global FUN_08098040\n.set FUN_08098040, _ZN4NedlD0Ev");

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V16(p) V4(p##a) V4(p##b) V4(p##c) V4(p##d)

struct hc_Mutex {
    ~hc_Mutex();
    int d[2];
};

struct nedl_qcmd;
struct nedl_qmsg;
struct nedl_qev;

template <class T> struct hc_Queue {
    ~hc_Queue();
    int d[12];
};

struct hc_Thread {
    virtual ~hc_Thread();
    virtual void t2();
    virtual void Stop();
    virtual void t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11(), t12();
    virtual int IsStopped();
    virtual void t14();
    int pad[15];
};

struct nedl_ev_thread : hc_Thread {
    hc_Queue<nedl_qev> queue;
};

struct nedl_i0 {
    virtual void k();
    virtual ~nedl_i0() {}
};

struct nedl_i1 {
    virtual void k();
    virtual ~nedl_i1() {}
    V16(a) V16(b) V4(c) V4(d) virtual void e0(), e1(), e2();
};

struct nedl_i2 {
    virtual void k();
    virtual ~nedl_i2() {}
    virtual void x0(), x1(), x2(), x3(), x4();
};

struct nedl_i3 {
    virtual void k();
    virtual ~nedl_i3() {}
    virtual void x0(), x1(), x2(), x3(), x4(), x5();
    int pad[18];
};

struct nedl_i4 {
    virtual void k();
    virtual ~nedl_i4() {}
};

struct nedl_rects {
    ~nedl_rects() throw();
    int d[10];
};

struct nedl_tracer {
    virtual void m0();
    virtual int End(int ctx);
};

struct nedl_trace {
    int pad[12];
    nedl_tracer *tracer;
    int ctx;
};

struct Nedl;
int nedl_output_stop(Nedl *self) __asm__("FUN_08098660");

struct Nedl : nedl_i0, nedl_i1, nedl_i2, nedl_i3, nedl_ev_thread, nedl_i4 {
    virtual void key();
    virtual ~Nedl();
    V16(a) V16(b) V16(c) V16(d) V16(e) virtual void f0(), f1(), f2();
    void Quit()
    {
        if (!IsStopped()) {
            nedl_output_stop(this);
            Stop();
        }
    }
    char pad[0x21c - 0xcc];
    char *m21c;
    char pad220[0x310 - 0x220];
    hc_Queue<nedl_qcmd *> m310;
    hc_Queue<nedl_qcmd *> m340;
    char pad370[0x394 - 0x370];
    nedl_rects m394;
    nedl_trace m3bc;
    char pad3f4[0x4bc - 0x3f4];
    hc_Queue<nedl_qmsg> m4bc;
    char pad4ec[0x508 - 0x4ec];
    hc_Mutex m508;
};

Nedl::~Nedl()
{
    Quit();
    delete[] m21c;
    nedl_trace *t = &m3bc;
    if (t->tracer && t->ctx != -1) {
        t->tracer->End(t->ctx);
        t->ctx = -1;
    }
}
