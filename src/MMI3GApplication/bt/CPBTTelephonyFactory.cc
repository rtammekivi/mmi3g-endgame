/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CPBTTelBasenwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10C_0950723cC1Ev=0x08409348 _ZN10C_095077d8C1EPvi=0x08409fb0 _ZN21CPBTTelStartupHandlerC1EPvi=0x08409a7c _ZN10C_09507630C1EPvi=0x0840979c _ZN10C_095074ccC1EPvi=0x08409480 _ZN10C_0950745cC1EPvi=0x084093b8 */
#include "CHBTrace.h"
#include "CPBTTelephonyFactory.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileTelFactory[] __asm__("s_09507194");
extern const char msgFactoryFailed[] __asm__("s_095071b0");
extern const CHBTraceInfo traceFactory __asm__("d_09cdb464");

bool CPBTTelephonyFactory::vf2()
{
    m_4 = new C_0950723c;
    if (m_4 == 0) {
        hbAssertFailed(53, sourceFileTelFactory);
        return false;
    }
    return true;
}

C_095077d8 *CPBTTelephonyFactory::createA(void *a, int b)
{
    return new C_095077d8(a, b);
}

CPBTTelStartupHandler *CPBTTelephonyFactory::createB(int a)
{
    CPBTTelStartupHandler *obj = 0;
    if (m_8 == 0)
        hbAssertFailed(0xa8, sourceFileTelFactory);
    else
        obj = new CPBTTelStartupHandler(m_8->m_20(), a);
    return obj;
}

C_09507630 *CPBTTelephonyFactory::createC(int a)
{
    C_09507630 *obj = 0;
    if (m_8 == 0)
        hbAssertFailed(0xb3, sourceFileTelFactory);
    else
        obj = new C_09507630(m_8->m_20(), a);
    return obj;
}

C_095074cc *CPBTTelephonyFactory::createD(int a)
{
    C_095074cc *obj = 0;
    if (m_8 == 0)
        hbAssertFailed(0xbe, sourceFileTelFactory);
    else
        obj = new C_095074cc(m_8->m_20(), a);
    return obj;
}

C_0950745c *CPBTTelephonyFactory::createE(int a)
{
    C_0950745c *obj = 0;
    if (m_8 == 0)
        hbAssertFailed(0xc9, sourceFileTelFactory);
    else
        obj = new C_0950745c(m_8->m_20(), a);
    return obj;
}

bool CPBTTelephonyFactory::vf3(void *a, int b, int c)
{
    bool ok = false;
    CHBTrace trace(&traceFactory);
    if ((m_8 = createA(a, b)) == 0)
        hbAssertFailed(63, sourceFileTelFactory);
    else if ((m_12 = createB(c)) == 0)
        hbAssertFailed(66, sourceFileTelFactory);
    else if ((m_16 = createC(c)) == 0)
        hbAssertFailed(69, sourceFileTelFactory);
    else if ((m_20 = createD(c)) == 0)
        hbAssertFailed(72, sourceFileTelFactory);
    else if ((m_24 = createE(c)) == 0)
        hbAssertFailed(75, sourceFileTelFactory);
    else
        ok = true;
    if (!ok) {
        trace.error(msgFactoryFailed);
        vf4();
    }
    return ok;
}

void CPBTTelephonyFactory::vf4()
{
    if (m_8)
        delete m_8;
    if (m_12)
        delete m_12;
    if (m_16)
        delete m_16;
    if (m_20)
        delete m_20;
    if (m_24)
        delete m_24;
    if (m_4)
        delete m_4;
    m_4 = 0;
    m_8 = 0;
    m_12 = 0;
    m_16 = 0;
    m_20 = 0;
    m_24 = 0;
}
