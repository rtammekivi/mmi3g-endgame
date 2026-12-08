/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CTTSRequestC1Ei=0x08486524 _ZN11CTTSRequestnwEj=0x0807e738 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTextToSpeechDevice __asm__("d_09cdcea8");
extern const char msgPlayTTS[] __asm__("s_09521d60");
extern const char msgPlayTTSFile[] __asm__("s_09521d8c");
extern const char msgTtsSetParam[] __asm__("s_09521dbc");
extern const char msgTtsGetParam[] __asm__("s_09521dec");
extern const char msgAbortPlayTTS[] __asm__("s_09521e1c");
extern const char msgPlayTTSGetStatus[] __asm__("s_09521e50");
extern const char msgPlayTTSWait[] __asm__("s_09521e88");
extern const char msgPreparePlayTTS[] __asm__("s_09521eb8");
extern const char msgPlayPreparedTTS[] __asm__("s_09521eec");
extern const char msgFlushPreparedTTS[] __asm__("s_09521f20");

struct CTTSRequest {
    CTTSRequest(int handle);
    void *operator new(unsigned size) throw();
    int m_0[2];
};

class CSGTextToSpeechApi {
public:
    int Call_PlayTTS(int a, int b, CTTSRequest *request) __asm__("FUN_08488684");
    int Call_PlayTTSFile(int a, int b, int c, CTTSRequest *request) __asm__("FUN_08488a20");
    int Call_TtsSetParam(int a, int b, int c, CTTSRequest *request) __asm__("FUN_0848858c");
    int Call_TtsGetParam(int a, int b, CTTSRequest *request) __asm__("FUN_084884ac");
    int Call_AbortPlayTTS(int a, int b, CTTSRequest *request) __asm__("FUN_08488884");
    int Call_PlayTTSGetStatus(int a, CTTSRequest *request) __asm__("FUN_084883f0");
    int Call_PlayTTSWait(int a, CTTSRequest *request) __asm__("FUN_08488334");
    int Call_PreparePlayTTS(int a, int b, CTTSRequest *request) __asm__("FUN_08488254");
    int Call_PlayPreparedTTS(int a, int b, CTTSRequest *request) __asm__("FUN_08488170");
    int Call_FlushPreparedTTS(int a, int b, CTTSRequest *request) __asm__("FUN_0848808c");
};

struct CTTSRegistry {
    int m_0;
    int lookup() __asm__("FUN_0806fb00");
};

class CSGTextToSpeechDevice {
public:
    void requestPlayTTSDomain(int a, int b) __asm__("FUN_084868a0");
    void requestPlayTTSFileDomain(int a, int b, int c) __asm__("FUN_08486950");
    void requestTtsSetParamDomain(int a, int b, int c) __asm__("FUN_08486a0c");
    void requestTtsGetParamDomain(int a, int b) __asm__("FUN_08486ac8");
    void requestAbortPlayTTSDomain(int a, int b) __asm__("FUN_08486b78");
    void requestPlayTTSGetStatusDomain(int a) __asm__("FUN_08486c28");
    void requestPlayTTSWaitDomain(int a) __asm__("FUN_08486cd0");
    void requestPreparePlayTTSDomain(int a, int b) __asm__("FUN_08486d78");
    void requestPlayPreparedTTSDomain(int a, int b) __asm__("FUN_08486e28");
    void requestFlushPreparedTTSDomain(int a, int b) __asm__("FUN_08486ed8");

private:
    void setBusy(int busy) __asm__("FUN_0848682c");

    char m_0[20];
    CTTSRegistry m_registry;
    char m_18[0x78];
    CSGTextToSpeechApi m_api;
};

void CSGTextToSpeechDevice::requestPlayTTSDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPlayTTS);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PlayTTS(a, b, request);
}

void CSGTextToSpeechDevice::requestPlayTTSFileDomain(int a, int b, int c)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPlayTTSFile);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PlayTTSFile(a, b, c, request);
}

void CSGTextToSpeechDevice::requestTtsSetParamDomain(int a, int b, int c)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgTtsSetParam);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_TtsSetParam(a, b, c, request);
}

void CSGTextToSpeechDevice::requestTtsGetParamDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgTtsGetParam);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_TtsGetParam(a, b, request);
}

void CSGTextToSpeechDevice::requestAbortPlayTTSDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgAbortPlayTTS);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_AbortPlayTTS(a, b, request);
}

void CSGTextToSpeechDevice::requestPlayTTSGetStatusDomain(int a)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPlayTTSGetStatus);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PlayTTSGetStatus(a, request);
}

void CSGTextToSpeechDevice::requestPlayTTSWaitDomain(int a)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPlayTTSWait);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PlayTTSWait(a, request);
}

void CSGTextToSpeechDevice::requestPreparePlayTTSDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPreparePlayTTS);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PreparePlayTTS(a, b, request);
}

void CSGTextToSpeechDevice::requestPlayPreparedTTSDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgPlayPreparedTTS);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_PlayPreparedTTS(a, b, request);
}

void CSGTextToSpeechDevice::requestFlushPreparedTTSDomain(int a, int b)
{
    CHBTrace trace(&traceTextToSpeechDevice);
    trace.info(msgFlushPreparedTTS);
    setBusy(1);
    int handle = m_registry.lookup();
    CTTSRequest *request = new CTTSRequest(handle);
    m_api.Call_FlushPreparedTTS(a, b, request);
}
