/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN15CNvWorkerThreadI16NvVideoIpcPacketLi32EED1Ev=FUN_08112bc0,_ZN15CNvWorkerThreadI16NvVideoIpcPacketLi32EED0Ev=FUN_08112c80 -lsda=FUN_08112bc0=d_0837c32e,FUN_08112c80=d_0837c334 */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" void _ZdlPv(void *p);

struct NvIface {
    const void *vt;
};

extern const char irm_vt[] __asm__("d_082b1cd4");
extern const char cb_vt[] __asm__("d_082b1cb8");
extern const char bc_vt[] __asm__("d_082b1c9c");

void irm_dtor1(NvIface *p) __asm__("FUN_08112ae0");
void irm_dtor1(NvIface *p)
{
    p->vt = irm_vt;
}

void irm_dtor0(NvIface *p) __asm__("FUN_08112b00");
void irm_dtor0(NvIface *p)
{
    p->vt = irm_vt;
    _ZdlPv(p);
}

void cb_dtor1(NvIface *p) __asm__("FUN_08112b20");
void cb_dtor1(NvIface *p)
{
    p->vt = cb_vt;
}

void cb_dtor0(NvIface *p) __asm__("FUN_08112b40");
void cb_dtor0(NvIface *p)
{
    p->vt = cb_vt;
    _ZdlPv(p);
}

void cb_nop3(NvIface *p) __asm__("FUN_08112b60");
void cb_nop3(NvIface *p)
{
}

void bc_dtor1(NvIface *p) __asm__("FUN_08112b80");
void bc_dtor1(NvIface *p)
{
    p->vt = bc_vt;
}

void bc_dtor0(NvIface *p) __asm__("FUN_08112ba0");
void bc_dtor0(NvIface *p)
{
    p->vt = bc_vt;
    _ZdlPv(p);
}

__asm__("\t.text\n\t.p2align 5");

struct CNvThread {
    virtual ~CNvThread();
    virtual void t1();
    char d[60];
};

template <class T> struct CNvQueue {
    ~CNvQueue();
    int d[12];
};

struct NvVideoIpcPacket;

template <class T, int N> struct CNvWorkerThread : CNvThread {
    CNvQueue<T> queue;
};

__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZTV15CNvWorkerThreadI16NvVideoIpcPacketLi32EE, 0x082b1c50");
__asm__(".set _ZN8CNvQueueI16NvVideoIpcPacketED1Ev, FUN_081129a0");

template struct CNvWorkerThread<NvVideoIpcPacket, 32>;
