/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN10CStrList2fC1Ev=0x080642b0 _ZN10CStrList2fD1Ev=0x0804d4b0 _ZN8CHandl2fC1Ev=0x084c23f4 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_2fa0 __asm__("d_09cde7c8");
extern int g_cfgKey_2fa0 __asm__("d_09cde79c");
extern int g_cfgObj_2fa0 __asm__("d_09cde7ac");
extern void *g_proxy_2fa0 __asm__("d_09a37944");
extern void *g_handler_2fa0 __asm__("d_09cde7d4");
extern const unsigned int g_ids_2fa0[15] __asm__("d_09539cf8");
extern const char s_2fa0_1[] __asm__("s_0953a284");
extern const char s_2fa0_2[] __asm__("s_0953a2c0");
extern const char s_2fa0_3[] __asm__("s_0953a2c8");
extern const char s_2fa0_4[] __asm__("s_0953a2dc");

struct CStrList2f {
    CStrList2f();
    ~CStrList2f();
    int size() const { return m_count; }
    const CHBString &at(int i) const __asm__("FUN_080643b4");
    int m_count;
    char m_pad[12];
};

struct CHandl2f {
    CHandl2f();
    char m[16];
};

extern "C" void F0807c09c(void *, void *, CHBString *) __asm__("FUN_0807c09c");
extern "C" void F084d7864(CStrList2f *) __asm__("FUN_084d7864");
extern "C" void F084d793c(void *) __asm__("FUN_084d793c");
extern "C" void *F084d78c8(const char *) __asm__("FUN_084d78c8");
extern "C" void F084d799c(void *, unsigned int, void *) __asm__("FUN_084d799c");

extern "C" int FUN_084c2fa0()
{
    CHBTrace trace(&trace_2fa0);
    CHBString role;
    F0807c09c(&g_cfgObj_2fa0, &g_cfgKey_2fa0, &role);
    CStrList2f roles;
    F084d7864(&roles);
    int i;
    for (i = 0; i < roles.size(); i++) {
        if (roles.at(i) == role)
            break;
    }
    if (i == roles.size()) {
        trace.error(s_2fa0_1, role.c_str());
        for (int j = 0; j < roles.size(); j++)
            trace.error(s_2fa0_2, roles.at(j).c_str());
    } else {
        if (g_proxy_2fa0 != 0)
            F084d793c(g_proxy_2fa0);
        g_proxy_2fa0 = F084d78c8(role.c_str());
        if (g_proxy_2fa0 != 0) {
            trace.info(s_2fa0_3, role.c_str());
            g_handler_2fa0 = new CHandl2f();
            for (unsigned int k = 0; k < 15; k++)
                F084d799c(g_proxy_2fa0, g_ids_2fa0[k], g_handler_2fa0);
            F084d799c(g_proxy_2fa0, 0x80000018U, g_handler_2fa0);
        } else {
            trace.error(s_2fa0_4);
        }
    }
    return 0;
}
