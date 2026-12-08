/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo traceMiscA __asm__("d_09cf8cf4");
extern const CHBTraceInfo traceMiscB __asm__("d_09cf8d24");
extern const char msgMiscA1[] __asm__("s_095f6e34");
extern const char msgMiscA2[] __asm__("s_095f6e80");
extern const char msgMiscB[] __asm__("s_095f6fa4");

void ipodModeTrace(void *self, const int &mode) __asm__("FUN_0878fd08");

void ipodModeTrace(void *, const int &mode)
{
    CHBTrace trace(&traceMiscA);
    if (mode == 1)
        trace.warning(msgMiscA1);
    else
        trace.info(msgMiscA2);
}

struct CPIPodHubOwner {
    void unsubscribeAll() __asm__("FUN_0878fdf8");

    int m_0;
    int m_4;
    void *m_hub;
};

void ipodHubCall(void *hub, unsigned id) __asm__("FUN_091832a8");

void CPIPodHubOwner::unsubscribeAll()
{
    CHBTrace trace(&traceMiscB);
    trace.warning(msgMiscB);
    ipodHubCall(m_hub, 0xc0000009);
    ipodHubCall(m_hub, 0xc0000005);
}

struct CPIPodDelegate {
    void call(const CMmePlaybackUpdate &u) __asm__("FUN_0878f208");
    void call2(const CMmePlaybackUpdate &u) __asm__("FUN_087b7724");

    char m_pad0[16];
    char *m_obj;
    unsigned m_id;
    unsigned m_fn;
    int m_delta;
};

typedef void (*CPIPodDelegateFn)(void *self, const CMmePlaybackUpdate &u);

void CPIPodDelegate::call(const CMmePlaybackUpdate &u)
{
    if (m_fn && u.id() == m_id) {
        CPIPodDelegateFn fn = (CPIPodDelegateFn)m_fn;
        if (m_fn & 1)
            fn = *(CPIPodDelegateFn *)(*(char **)(m_obj + m_delta) + m_fn - 1);
        fn(m_obj + m_delta, u);
    }
}

void CPIPodDelegate::call2(const CMmePlaybackUpdate &u)
{
    if (m_fn && u.id() == m_id) {
        CPIPodDelegateFn fn = (CPIPodDelegateFn)m_fn;
        if (m_fn & 1)
            fn = *(CPIPodDelegateFn *)(*(char **)(m_obj + m_delta) + m_fn - 1);
        fn(m_obj + m_delta, u);
    }
}

extern const CHBTraceInfo traceMiscC __asm__("d_09cf9ed4");
extern const char msgMiscC[] __asm__("s_0960ff78");

void ipodEntryTrace(void *self, const CPFolderPathEntry &entry) __asm__("FUN_087b7c44");

void ipodEntryTrace(void *, const CPFolderPathEntry &entry)
{
    CHBTrace trace(&traceMiscC);
    if (trace.isEnabled(8) && trace.isEnabled(64))
        trace.debug(msgMiscC, entry.m_id, entry.m_name.c_str(), entry.m_flags);
}

extern const CHBTraceInfo traceMiscE __asm__("d_09cf8d78");
extern const char msgMiscE[] __asm__("s_095f71e4");

struct CPIPodSubHandler {
    void handle(const long long &a, const int &b) __asm__("FUN_087bdb48");
};

struct CPIPodHandlerOwner {
    void forward(const long long &a, const int &b) __asm__("FUN_0879039c");

    char m_pad0[92];
    CPIPodSubHandler m_sub;
};

void CPIPodHandlerOwner::forward(const long long &a, const int &b)
{
    CHBTrace trace(&traceMiscE);
    trace.info(msgMiscE, b, a);
    m_sub.handle(a, b);
}

extern const CHBTraceInfo traceMiscF __asm__("d_09cfa150");
extern const char msgMiscF[] __asm__("s_09610420");

int ipodField16(void *p) __asm__("FUN_087a4f10");

class CPIPodVirtualOwner {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35(int a, int b);

    void refresh() __asm__("FUN_087b8ce4");

    char m_pad[0x484 - 4];
    int m_484;
    char m_pad488[0x4ac - 0x488];
    char m_4ac[4];
};

void CPIPodVirtualOwner::refresh()
{
    CHBTrace trace(&traceMiscF);
    trace.info(msgMiscF);
    vf35(m_484, ipodField16(m_4ac));
}
