/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhoneHandsfree __asm__("d_09cddc98");
extern const char msgRespSetHandsfree[] __asm__("s_0952fe74");

void CSGTelDevPhone::Resp_SetHandsfree(const int &result, int gcf)
{
    CHBTrace trace(&traceTelDevPhoneHandsfree);
    trace.info(msgRespSetHandsfree, gcf, result);
    int code;
    (*(CbFn1 *)(*(char **)callbacks() + 0x1bc))(callbacks(), &(code = (*(MapFn *)(*(char **)this + 0x1d0))(this, result, gcf)));
}

typedef void (*CbFnDial)(void *, const int *, const int *, const int *);

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgRespDial[] __asm__("s_0952f784");
extern const char msgRespSelectNetworkOperator[] __asm__("s_0952edd4");
extern const int noRequestId __asm__("d_09931fc8");

void CSGTelDevPhone::Resp_Dial(const int &a, const int &b, const int &c, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespDial, gcf, a, b, c);
    int code;
    (*(CbFnDial *)(*(char **)callbacks() + 0x17c))(callbacks(), &a, &(code = (*(MapFn *)(*(char **)this + 0x1d0))(this, b, gcf)), &c);
}

void CSGTelDevPhone::Resp_SelectNetworkOperator(const int &a, const int &b, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRespSelectNetworkOperator, a, b, gcf);
    m_ids[3] = noRequestId;
    int code;
    (*(CbFn *)(*(char **)callbacks() + 0xfc))(callbacks(), &(code = (*(MapFn *)(*(char **)this + 0x1d0))(this, a, gcf)), &b);
}

extern const char msgPhoneEvSuppservice[] __asm__("s_0953024c");
extern const char msgPhoneEvSuppserviceUssd[] __asm__("s_09530298");
extern const char strEmpty[] __asm__("s_095302ec");
extern const char errPhoneEvSuppservice[] __asm__("s_095302f0");

void CSGTelDevPhone::Evnt_PhoneEvSuppservice(const int &a, const int &b, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvSuppservice, a, b, gcf);
    if (gcf == 0) {
        int state = a;
        if (state == 1) {
            trace.info(msgPhoneEvSuppserviceUssd);
            *(int *)((char *)this + 0x270) = state;
            *(CHBString *)((char *)this + 0x274) = strEmpty;
        }
        (*(CbFn *)(*(char **)callbacks() + 0x158))(callbacks(), &a, &b);
    } else {
        trace.error(errPhoneEvSuppservice);
    }
}
