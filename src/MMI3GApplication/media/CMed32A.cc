/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#pragma interface
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

void CPMMEPlayerPresCtrl::sync()
{
    CPMMEDevice *d;
    switch (m_8dc) {
    case 7:
        d = m_294;
        break;
    case 2:
        d = m_290;
        break;
    default:
        return;
    }
    if (d) {
        int *p = &d->m_loader.m_0;
        if (d->m_d8 == 2)
            applyState(p[1]);
    }
}

extern const CHBTraceInfo t0877bf84 __asm__("d_09cf8498");
extern const char ma0877bf84[] __asm__("s_095ec9a0");
extern const char mb0877bf84[] __asm__("s_095ec9f0");

void CPMMEPlayerPresCtrl::resetMaxDriveTemperature()
{
    CHBTrace trace(&t0877bf84);
    CPMMEDevice *d = m_290;
    int *p = &d->m_ac.m_0;
    if (d->m_dc == 2) {
        int v = p[2];
        trace.info(ma0877bf84, v);
        if (v >= -199 && v <= 199)
            m_57c.m_value = v;
        else {
            register int k __asm__("r2") = 0;
            m_57c.m_value = k;
        }
        trace.info(mb0877bf84, m_57c.m_value);
        m_480.get().set(m_57c.m_value);
        listener()->notifyTemperature(m_57c.m_value);
    }
}

extern const CHBTraceInfo t0877c174 __asm__("d_09cf84b0");
extern const char ma0877c174[] __asm__("s_095eca68");
extern const char mb0877c174[] __asm__("s_095ecac8");

void CPMMEPlayerPresCtrl::processEmptyGeneralData()
{
    CHBTrace trace(&t0877c174);
    trace.info(ma0877c174);
    if (m_57c.m_value != 0xfffffff) {
        trace.info(mb0877c174, m_57c.m_value);
        m_480.get().set(m_57c.m_value);
    }
    m_5bc = 1;
    CPMMEFlags &f = m_63c;
    f.m_24 = 1;
    f.m_18 = 1;
    s121(1);
}

extern const CHBTraceInfo t0877c618 __asm__("d_09cf8678");
extern const char ma0877c618[] __asm__("s_095ecb74");
extern const char mb0877c618[] __asm__("s_095ecba0");
extern const char mc0877c618[] __asm__("s_095ecbc0");

void CPMMEPlayerPresCtrl::requestSetEnable(const int &enable)
{
    CHBTrace trace(&t0877c618);
    int t = -(enable == 0);
    trace.info(ma0877c618, t + 1);
    if (enable == 1) {
        trace.info(mb0877c618);
        enableDevices();
        m_2b4.start(20000, 1);
        s7(2);
        s5(0);
        m_30c.sendEvent(0, 0x20241, 0);
        m_30c.sendEvent(0, 0x2034e, 0);
        m_30c.sendCommand(3, 18, 0);
    } else {
        trace.info(mc0877c618);
        disableDevices();
        s7(2);
    }
    s121(enable);
}

extern const CHBTraceInfo t0877de4c __asm__("d_09cf857c");
extern const char ma0877de4c[] __asm__("s_095ed688");
extern const char mb0877de4c[] __asm__("s_095ed690");
extern const char mc0877de4c[] __asm__("s_095ed698");
extern const char md0877de4c[] __asm__("s_095ed6c4");
void ev0877de4c(void *o, const int &code, int a, int b, int c) __asm__("FUN_08390948");
void ev0877de4cb(void *o, const int &code, int t, int b, int c) __asm__("FUN_083909fc");
int now0877de4c() __asm__("FUN_09206f84");

void CPMMEPlayerPresCtrl::handleEvent(const int *e)
{
    CHBTrace trace(&t0877de4c);
    char *obj = *(char **)((char *)this + 0x474);
    int *flag = (int *)(obj + 100);
    if (*(int *)(obj + 0xec) == 2) {
        trace.info(mc0877de4c, *flag ? ma0877de4c : mb0877de4c);
        if (*flag == 1) {
            trace.info(md0877de4c);
            char *base = (char *)this + 0x43c;
            ev0877de4c(*(void **)(base + 56), 19, 49, 1, 1);
            {
                unsigned char b = *(*(char **)(base + 60) + 64);
                void *o = *(void **)(base + 56);
                ev0877de4cb(o, 9, now0877de4c(), b, 1);
            }
            {
                unsigned char b = *(*(char **)(base + 60) + 64);
                void *o = *(void **)(base + 56);
                ev0877de4cb(o, 11, now0877de4c(), b, 3);
            }
        }
    }
}
