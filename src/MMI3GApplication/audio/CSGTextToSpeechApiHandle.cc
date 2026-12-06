/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CTTSDomainC1Ev=0x084878b0 _ZN10CTTSDomainD1Ev=0x084878d8 */
#include "CHBTrace.h"
#include "CTelDevApi.h"

class CTTSDomain {
public:
    CTTSDomain();
    ~CTTSDomain();
    int value() __asm__("FUN_084878f8");

private:
    char m_0[12];
};

class CSGTextToSpeechApi {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Resp_PlayTTSDomain(const int &, int, int);
    virtual void Resp_PlayTTSFileDomain(const int &, int, int);
    virtual void Resp_TTSSetParamDomain(const int &, int, int);
    virtual void s8();
    virtual void Resp_AbortPlayTTSDomain(const int &, int, int);
    virtual void Resp_PlayTTSGetStatusDomain(const int &, int, int);
    virtual void Resp_PlayTTSWaitDomain(const int &, int, int);
    virtual void s12();
    virtual void Resp_PlayTTSDomainPrepared(const int &, int, int);
    virtual void Resp_TTSDomainFlush(const int &, int, int);
    void HandleResp_prompt_PlayTTSDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487908");
    void HandleResp_prompt_PlayTTSFileDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_084879d4");
    void HandleResp_prompt_TTSSetParamDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487a80");
    void HandleResp_prompt_AbortPlayTTSDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487c38");
    void HandleResp_prompt_PlayTTSGetStatusDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487ce4");
    void HandleResp_prompt_PlayTTSWaitDomain(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487d90");
    void HandleResp_prompt_PlayTTSDomainPrepared(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487f18");
    void HandleResp_prompt_TTSDomainFlush(CBSSArgs *msg, int gcf, int x) __asm__("FUN_08487fc4");
};

extern const CHBTraceInfo trace_PlayTTSDomain __asm__("d_09cdcf8c");
extern const char msg_PlayTTSDomain[] __asm__("s_09522730");
extern const char name_PlayTTSDomain[] __asm__("s_09522778");
extern const CHBTraceInfo trace_PlayTTSFileDomain __asm__("d_09cdcf74");
extern const char msg_PlayTTSFileDomain[] __asm__("s_0952278c");
extern const char name_PlayTTSFileDomain[] __asm__("s_095227d8");
extern const CHBTraceInfo trace_TTSSetParamDomain __asm__("d_09cdcf5c");
extern const char msg_TTSSetParamDomain[] __asm__("s_095227f0");
extern const char name_TTSSetParamDomain[] __asm__("s_0952283c");
extern const CHBTraceInfo trace_AbortPlayTTSDomain __asm__("d_09cdcf2c");
extern const char msg_AbortPlayTTSDomain[] __asm__("s_095228c4");
extern const char name_AbortPlayTTSDomain[] __asm__("s_09522910");
extern const CHBTraceInfo trace_PlayTTSGetStatusDomain __asm__("d_09cdcf14");
extern const char msg_PlayTTSGetStatusDomain[] __asm__("s_0952292c");
extern const char name_PlayTTSGetStatusDomain[] __asm__("s_0952297c");
extern const CHBTraceInfo trace_PlayTTSWaitDomain __asm__("d_09cdcefc");
extern const char msg_PlayTTSWaitDomain[] __asm__("s_0952299c");
extern const char name_PlayTTSWaitDomain[] __asm__("s_095229e8");
extern const CHBTraceInfo trace_PlayTTSDomainPrepared __asm__("d_09cdcecc");
extern const char msg_PlayTTSDomainPrepared[] __asm__("s_09522a74");
extern const char name_PlayTTSDomainPrepared[] __asm__("s_09522ac4");
extern const CHBTraceInfo trace_TTSDomainFlush __asm__("d_09cdceb4");
extern const char msg_TTSDomainFlush[] __asm__("s_09522ae0");
extern const char name_TTSDomainFlush[] __asm__("s_09522b28");

void CSGTextToSpeechApi::HandleResp_prompt_PlayTTSDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_PlayTTSDomain);
    trace.info(msg_PlayTTSDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_PlayTTSDomain, &a0))
            gcf = 1;
    }
    Resp_PlayTTSDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_PlayTTSFileDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_PlayTTSFileDomain);
    trace.info(msg_PlayTTSFileDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_PlayTTSFileDomain, &a0))
            gcf = 1;
    }
    Resp_PlayTTSFileDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_TTSSetParamDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_TTSSetParamDomain);
    trace.info(msg_TTSSetParamDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_TTSSetParamDomain, &a0))
            gcf = 1;
    }
    Resp_TTSSetParamDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_AbortPlayTTSDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_AbortPlayTTSDomain);
    trace.info(msg_AbortPlayTTSDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_AbortPlayTTSDomain, &a0))
            gcf = 1;
    }
    Resp_AbortPlayTTSDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_PlayTTSGetStatusDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_PlayTTSGetStatusDomain);
    trace.info(msg_PlayTTSGetStatusDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_PlayTTSGetStatusDomain, &a0))
            gcf = 1;
    }
    Resp_PlayTTSGetStatusDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_PlayTTSWaitDomain(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_PlayTTSWaitDomain);
    trace.info(msg_PlayTTSWaitDomain, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_PlayTTSWaitDomain, &a0))
            gcf = 1;
    }
    Resp_PlayTTSWaitDomain(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_PlayTTSDomainPrepared(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_PlayTTSDomainPrepared);
    trace.info(msg_PlayTTSDomainPrepared, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_PlayTTSDomainPrepared, &a0))
            gcf = 1;
    }
    Resp_PlayTTSDomainPrepared(a0.value(), gcf, x);
}

void CSGTextToSpeechApi::HandleResp_prompt_TTSDomainFlush(CBSSArgs *msg, int gcf, int x)
{
    CHBTrace trace(&trace_TTSDomainFlush);
    trace.info(msg_TTSDomainFlush, gcf);
    CTTSDomain a0;
    if (gcf == 0) {
        if (!msg->getArg(name_TTSDomainFlush, &a0))
            gcf = 1;
    }
    Resp_TTSDomainFlush(a0.value(), gcf, x);
}
