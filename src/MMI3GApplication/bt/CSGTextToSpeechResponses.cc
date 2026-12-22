/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CTextToSpeechContext {
public:
    virtual ~CTextToSpeechContext();
    int m_id;
};

class CTextToSpeechObject {
public:
    virtual ~CTextToSpeechObject();

private:
    int m_4[4];
};

class CTextToSpeechStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void playTTSDomainResponse(const int &result);
    virtual void playTTSFileDomainResponse(const int &result);
    virtual void ttsSetParamDomainResponse(const int &result);
    virtual void v19();
    virtual void abortPlayTTSDomainResponse(const int &result);
    virtual void playTTSGetStatusDomainResponse(const int &result);
    virtual void playTTSWaitDomainResponse(const int &result);
    virtual void v23();
    virtual void playTTSDomainPreparedResponse(const int &result);
    virtual void ttsDomainFlushResponse(const int &result);
    void setContext(int id) __asm__("FUN_0806f7f0");
};

class CSGTextToSpeechDevice : public CTextToSpeechObject, public CTextToSpeechStub {
public:
    void speechStateChanged(int state) __asm__("FUN_0848682c");
    int resultCode(const int *result, int error) __asm__("FUN_08486f7c") __attribute__((pure));
    void Resp_prompt_PlayTTSDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_08486fac");
    void Resp_prompt_PlayTTSFileDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_08487074");
    void Resp_prompt_TTSSetParamDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_0848713c");
    void Resp_prompt_AbortPlayTTSDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_084872d0");
    void Resp_prompt_PlayTTSGetStatusDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_08487398");
    void Resp_prompt_PlayTTSWaitDomain(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_08487460");
    void Resp_prompt_PlayTTSDomainPrepared(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_084875f4");
    void Resp_prompt_TTSDomainFlush(const int *result, int error, CTextToSpeechContext *context) __asm__("FUN_084876bc");
};

extern const CHBTraceInfo traceTextToSpeech __asm__("d_09cdcea8");
extern const char s_09521f58[] __asm__("s_09521f58");
extern const char s_09521f8c[] __asm__("s_09521f8c");
extern const char s_09521fe8[] __asm__("s_09521fe8");
extern const char s_09522020[] __asm__("s_09522020");
extern const char s_09522080[] __asm__("s_09522080");
extern const char s_095220b8[] __asm__("s_095220b8");
extern const char s_095221b0[] __asm__("s_095221b0");
extern const char s_095221e8[] __asm__("s_095221e8");
extern const char s_0952224c[] __asm__("s_0952224c");
extern const char s_09522288[] __asm__("s_09522288");
extern const char s_095222f0[] __asm__("s_095222f0");
extern const char s_09522328[] __asm__("s_09522328");
extern const char s_09522424[] __asm__("s_09522424");
extern const char s_09522460[] __asm__("s_09522460");
extern const char s_095224c4[] __asm__("s_095224c4");
extern const char s_095224f8[] __asm__("s_095224f8");

void CSGTextToSpeechDevice::Resp_prompt_PlayTTSDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_09521f58);
    if (context == 0) {
        trace.error(s_09521f8c);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        playTTSDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_PlayTTSFileDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_09521fe8);
    if (context == 0) {
        trace.error(s_09522020);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        playTTSFileDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_TTSSetParamDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_09522080);
    if (context == 0) {
        trace.error(s_095220b8);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        ttsSetParamDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_AbortPlayTTSDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_095221b0);
    if (context == 0) {
        trace.error(s_095221e8);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        abortPlayTTSDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_PlayTTSGetStatusDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_0952224c);
    if (context == 0) {
        trace.error(s_09522288);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        playTTSGetStatusDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_PlayTTSWaitDomain(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_095222f0);
    if (context == 0) {
        trace.error(s_09522328);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        playTTSWaitDomainResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_PlayTTSDomainPrepared(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_09522424);
    if (context == 0) {
        trace.error(s_09522460);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        playTTSDomainPreparedResponse(resultCode(result, error));
        delete context;
    }
}

void CSGTextToSpeechDevice::Resp_prompt_TTSDomainFlush(const int *result, int error, CTextToSpeechContext *context)
{
    CHBTrace trace(&traceTextToSpeech);
    trace.info(s_095224c4);
    if (context == 0) {
        trace.error(s_095224f8);
    } else {
        speechStateChanged(0);
        setContext(context->m_id);
        ttsDomainFlushResponse(resultCode(result, error));
        delete context;
    }
}
