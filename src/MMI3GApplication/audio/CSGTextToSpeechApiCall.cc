/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CTTSMessageC1EPv13CBSSMessageId=0x08488070 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CTTSMessage {
public:
    CTTSMessage(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTextToSpeechApi {
public:
    int Call_prompt_PlayTTSWaitDomain(const CHBString &a, int b) __asm__("FUN_08488334");
    int Call_prompt_PlayTTSGetStatusDomain(const CHBString &a, int b) __asm__("FUN_084883f0");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

extern const CHBTraceInfo tracePlayTTSWaitDomain __asm__("d_09cdcf08");
extern const char msgPlayTTSWaitDomain[] __asm__("s_09522c64");
extern const CBSSMessageId idPlayTTSWaitDomain __asm__("d_09522c98");
extern const char namePlayTTSWaitDomain[] __asm__("s_09522ca0");
extern const CHBTraceInfo tracePlayTTSGetStatusDomain __asm__("d_09cdcf20");
extern const char msgPlayTTSGetStatusDomain[] __asm__("s_09522cbc");
extern const char idPlayTTSGetStatusDomainPad[] __asm__("d_09522cf5");
extern const char namePlayTTSGetStatusDomain[] __asm__("s_09522d00");
extern const char argDomain[] __asm__("s_09522b94");

int CSGTextToSpeechApi::Call_prompt_PlayTTSWaitDomain(const CHBString &a, int b)
{
    CHBTrace trace(&tracePlayTTSWaitDomain);
    trace.info(msgPlayTTSWaitDomain);
    CTTSMessage msg(this, idPlayTTSWaitDomain);
    CBSSHandleT *handle = lookup(namePlayTTSWaitDomain);
    if (handle != 0 && handle->checkStr(argDomain, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTextToSpeechApi::Call_prompt_PlayTTSGetStatusDomain(const CHBString &a, int b)
{
    CHBTrace trace(&tracePlayTTSGetStatusDomain);
    trace.info(msgPlayTTSGetStatusDomain);
    CTTSMessage msg(this, *(const CBSSMessageId *)(idPlayTTSGetStatusDomainPad + 3));
    CBSSHandleT *handle = lookup(namePlayTTSGetStatusDomain);
    if (handle != 0 && handle->checkStr(argDomain, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}
