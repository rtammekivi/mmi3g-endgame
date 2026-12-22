/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN13CBthsApiReplyC1EP9GCFStruct=0x08fd14c4 _ZN12CtemicscpapiC2EPKc=0x089eab48 _ZN12CtemicscpapiD2Ev=0x089ec67c _ZTV13CtemicBthsApi=0x099532b4 _ZN13CtemicBthsApiC1EPKcS1_S1_=0x08fbd978 _ZN13CtemicBthsApiD1Ev=0x08fbda6c _ZN13CtemicBthsApiD0Ev=0x08fbdaec */

#include "CtemicBthsApiState.h"
#include "CHBTrace.h"

extern "C" unsigned textLength(const char *s) __asm__("FUN_0804cc08");
extern "C" int formatText(char *buffer, const char *format, ...) __asm__("FUN_0804bf58");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *p) __asm__("FUN_0807e3c4");
extern const char sourceFile[] __asm__("s_09961b88");
extern const char *const registrationFormats[] __asm__("d_09a5c974");
extern const CHBTraceInfo traceConstructor __asm__("d_09d78dd4");
extern const char msgNoConnection[] __asm__("s_09961b9c");
extern const char msgCreate[] __asm__("s_09961bd8");
extern const char msgNoListMemory[] __asm__("s_09961c18");
extern const char msgNoMessageMemory[] __asm__("s_09961c68");

CtemicBthsApi::CtemicBthsApi(const char *threadName, const char *serviceName, const char *connectionType)
    : Ctemicscpapi(threadName), m_registrationMessages(0)
{
    CHBTrace trace(&traceConstructor);
    m_152 = false;
    if (!((serviceName ? 1 : (hbAssertFailed(797, sourceFile), 0)) && (connectionType ? 1 : (hbAssertFailed(798, sourceFile), 0)))) {
        hbFatal(800, sourceFile, msgNoConnection);
    } else {
        trace.info(msgCreate, threadName, serviceName, connectionType);
        m_serviceName = serviceName;
        m_connectionType = connectionType;
    }
}

CtemicBthsApi::~CtemicBthsApi()
{
    int i = 0;
    if (m_registrationMessages) {
        for (; m_registrationMessages[i]; i++)
            hbFree(m_registrationMessages[i]);
        hbFree(m_registrationMessages);
    }
}

char **CtemicBthsApi::getSSSRegistrationMsg()
{
    int count = 0;
    int size = textLength(getServiceName());
    size += textLength(getServiceName());
    if (m_registrationMessages == 0) {
        m_registrationMessages = (char **)hbMalloc(336);
        if (m_registrationMessages == 0) {
            hbFatal(857, sourceFile, msgNoListMemory);
            return 0;
        }
        for (; registrationFormats[count]; count++) {
            m_registrationMessages[count] = (char *)hbMalloc(textLength(registrationFormats[count]) + size);
            if (m_registrationMessages[count])
                formatText(m_registrationMessages[count], registrationFormats[count], getServiceName(), getServiceName());
            else
                hbFatal(874, sourceFile, msgNoMessageMemory);
        }
        m_registrationMessages[count] = 0;
    }
    return m_registrationMessages;
}
