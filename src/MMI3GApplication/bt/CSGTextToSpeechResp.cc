/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTtsDev __asm__("d_09cdcea8");
extern const char msgTtsGetParamDomain[] __asm__("s_09522118");
extern const char msgTtsGetParamDomainErr[] __asm__("s_09522150");
extern const char msgTtsPlayPrepare[] __asm__("s_09522388");
extern const char msgTtsPlayPrepareErr[] __asm__("s_095223c0");

class CTtsCtx {
public:
    virtual ~CTtsCtx();
    int m_id;
};

class CTtsBase {
public:
    virtual ~CTtsBase();
    char m_4[16];
};

class CTtsSub {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int c, const int &res);
    virtual void v20(int c, const int &res);
    virtual void v21(int c, const int &res);
    virtual void v22(int c, const int &res);
    virtual void v23(int c, const int &res);
    void setCtx(int id) __asm__("FUN_0806f7f0");
};

class CSGTextToSpeechDeviceResp : public CTtsBase, public CTtsSub {
public:
    void setBusy(int v) __asm__("FUN_0848682c");
    int mapResult(const int *a, int b) __asm__("FUN_08486f7c") __attribute__((pure));
    void Resp_prompt_TTSGetParamDomain(const int *a, int c, int b, CTtsCtx *ctx) __asm__("FUN_08487204");
    void Resp_prompt_PlayTTSDomainPrepare(const int *a, int c, int b, CTtsCtx *ctx) __asm__("FUN_08487528");
};

void CSGTextToSpeechDeviceResp::Resp_prompt_TTSGetParamDomain(const int *a, int c, int b, CTtsCtx *ctx)
{
    CHBTrace trace(&traceTtsDev);
    trace.info(msgTtsGetParamDomain);
    if (ctx == 0) {
        trace.error(msgTtsGetParamDomainErr);
    } else {
        setBusy(0);
        setCtx(ctx->m_id);
        v19(c, mapResult(a, b));
        delete ctx;
    }
}

void CSGTextToSpeechDeviceResp::Resp_prompt_PlayTTSDomainPrepare(const int *a, int c, int b, CTtsCtx *ctx)
{
    CHBTrace trace(&traceTtsDev);
    trace.info(msgTtsPlayPrepare);
    if (ctx == 0) {
        trace.error(msgTtsPlayPrepareErr);
    } else {
        setBusy(0);
        setCtx(ctx->m_id);
        v23(c, mapResult(a, b));
        delete ctx;
    }
}
