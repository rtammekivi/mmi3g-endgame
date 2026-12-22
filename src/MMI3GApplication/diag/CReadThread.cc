/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBThreadC2Ev=0x08c781e8 _ZTV11CReadThread=0x095950c4 _ZN11CReadThreadC1ERK17CWorkerThreadInfo=0x085e610c */
#include "CPDiagSer.h"

enum { THREAD_CONTINUE = 5 };

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0") __attribute__((const));
extern "C" int readFile(int file, void *data, unsigned size) __asm__("FUN_0804af98");
extern "C" const char *errorText(int error) __asm__("FUN_080491bc");

extern const CHBTraceInfo traceConstructor __asm__("d_09ce1f88");
extern const CHBTraceInfo traceExecute __asm__("d_09ce1f7c");
extern const char sConstructed[] __asm__("s_09595120");
extern const char sBytesRead[] __asm__("s_09595144");
extern const char sSendEvent[] __asm__("s_09595164");

CReadThread::CReadThread(const CWorkerThreadInfo &info)
{
    CHBTrace trace(&traceConstructor);
    m_file = info.m_file;
    m_expected = info.m_text;
    m_device = info.m_device;
    trace.info(sConstructed);
}

int CReadThread::execute()
{
    CHBTrace trace(&traceExecute);
    if (m_file) {
        char buffer[100];
        int count = readFile(m_file, buffer, sizeof(buffer) - 1);
        trace.info(sBytesRead, count, *__get_errno_ptr(), errorText(*__get_errno_ptr()));
        if (count > 0) {
            buffer[count] = 0;
            m_received += buffer;
            CHBStringIterator begin = m_received.begin();
            CHBStringIterator found = m_received.find(m_expected, begin);
            if (m_received.end() != found) {
                trace.info(sSendEvent);
                sendEvent();
            }
            m_received = m_received.mid(m_expected.length() - 1);
        }
    }
    return THREAD_CONTINUE;
}
