/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV7ge_Dblk = 0x082bb1e8");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8ge_QueueC1Ei, FUN_081e97c0");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread4StopEv, FUN_081680e0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8ge_QueueD1Ev, FUN_081e9940");

extern const char ge_name[] __asm__("s_082bb22c");

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual void t0();
    ~CNvThread();
    void Create(int x);
    void Stop();
    char pad[60];
};

struct CNvEvent {
    int d[2];
    CNvEvent(int a, int b);
    ~CNvEvent();
};

struct ge_Queue {
    int d[12];
    ge_Queue(int n);
    ~ge_Queue();
};

struct ge_Dblk : CNvThread {
    int a;
    int b;
    int c;
    int x4c;
    int x50[6];
    int x68;
    int x6c;
    int x70;
    ge_Queue queue;
    CNvEvent ev0;
    CNvEvent ev1;
    ge_Dblk(int a, int b, int c);
    virtual void k0();
    virtual ~ge_Dblk();
};

ge_Dblk::ge_Dblk(int a, int b, int c)
    : CNvThread(ge_name, 0, 0), a(a), b(b), c(c), x4c(0), x68(0), x6c(0), x70(0), queue(10), ev0(0, 0), ev1(0, 0)
{
    Create(0);
}

ge_Dblk::~ge_Dblk()
{
    Stop();
}

__asm__(".global FUN_081e8520\n.set FUN_081e8520, _ZN7ge_DblkC2Eiii\n"
        ".global FUN_081e86c0\n.set FUN_081e86c0, _ZN7ge_DblkC1Eiii\n"
        ".global FUN_081e8860\n.set FUN_081e8860, _ZN7ge_DblkD2Ev\n"
        ".global FUN_081e89e0\n.set FUN_081e89e0, _ZN7ge_DblkD1Ev\n"
        ".global FUN_081e8b60\n.set FUN_081e8b60, _ZN7ge_DblkD0Ev");
