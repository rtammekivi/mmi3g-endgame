/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceNoProxy __asm__("d_09cde7c8");

extern const char paramTableReadOperatorListId[] __asm__("d_09cde780");
extern const char paramKeyReadOperatorListId[] __asm__("d_09cde770");
extern const char msgReadOperatorListIdNoProxy[] __asm__("s_09539d34");
extern const char paramTableMemoryDialId[] __asm__("d_09cde590");
extern const char paramKeyMemoryDialId[] __asm__("d_09cde580");
extern const char msgMemoryDialIdNoProxy[] __asm__("s_09539fc0");
extern const char paramTableMPY_SelectId[] __asm__("d_09cde468");
extern const char paramKeyMPY_SelectId[] __asm__("d_09cde458");
extern const char msgMPY_SelectIdNoProxy[] __asm__("s_0953a1d8");
void getParam(const void *table, const void *key, int *out) __asm__("FUN_0807c07c");
extern const char paramTableHangup[] __asm__("d_09cde64c");
extern const char paramKeyHangup[] __asm__("d_09cde63c");
extern const char msgHangupNoProxy[] __asm__("s_09539eb8");

void getStringParam(const void *table, const void *key, CHBString *out) __asm__("FUN_0807c09c");
extern const char paramTableDial[] __asm__("d_09cde678");
extern const char paramKeyDial[] __asm__("d_09cde668");
extern const char msgDialNoProxy[] __asm__("s_09539e88");

class CTelProxy {
public:
    int Dial(void *cb, const CHBString &number) __asm__("FUN_084d7ebc");
    int ReadOperatorListId(void *cb, int id) __asm__("FUN_084d7b58");
    int MemoryDialId(void *cb, int id) __asm__("FUN_084d8004");
    int MPY_SelectId(void *cb, int id) __asm__("FUN_084d82e0");
    int HangupId(void *cb, int id) __asm__("FUN_084d7f20");
    int Hold(void *cb) __asm__("FUN_084d8058");
    int Resume(void *cb) __asm__("FUN_084d80a0");
    int RH_Hold(void *cb) __asm__("FUN_084d80e8");
    int RH_Accept(void *cb) __asm__("FUN_084d8130");
    int RH_Reject(void *cb) __asm__("FUN_084d8178");
    int MPY_Swap(void *cb) __asm__("FUN_084d81c0");
    int MPY_Conference(void *cb) __asm__("FUN_084d8208");
    int MPY_Reject(void *cb) __asm__("FUN_084d8250");
    int MPY_Replace(void *cb) __asm__("FUN_084d8298");
    int MPY_CallTransfer(void *cb) __asm__("FUN_084d8334");
    int Accept(void *cb) __asm__("FUN_084d7fbc");
    int GetPINCount(void *cb) __asm__("FUN_084d7a30");
    int HangupAll(void *cb) __asm__("FUN_084d7f74");
    void SSCallBarringAbort() __asm__("FUN_084d7dac");
    void SelectNetworkOperatorAbort() __asm__("FUN_084d7b30");
    void ReadOperatorListAbort() __asm__("FUN_084d7bac");
};

extern CTelProxy *telProxy __asm__("d_09a37944");
extern void *telProxyCb __asm__("d_09cde7d4");
extern const char msgHold[] __asm__("s_09539ff8");
extern const char msgResume[] __asm__("s_0953a028");
extern const char msgRH_Hold[] __asm__("s_0953a05c");
extern const char msgRH_Accept[] __asm__("s_0953a090");
extern const char msgRH_Reject[] __asm__("s_0953a0c4");
extern const char msgMPY_Swap[] __asm__("s_0953a0f8");
extern const char msgMPY_Conference[] __asm__("s_0953a12c");
extern const char msgMPY_Reject[] __asm__("s_0953a168");
extern const char msgMPY_Replace[] __asm__("s_0953a1a0");
extern const char msgMPY_CallTransfer[] __asm__("s_0953a210");
extern const char msgAccept[] __asm__("s_09539f8c");
extern const char msgGetPINCount[] __asm__("s_09539f54");
extern const char msgHangupAll[] __asm__("s_09539eec");
extern const char msgSSCallBarringAbort[] __asm__("s_09539e48");
extern const char msgSelectNetworkOperatorAbort[] __asm__("s_09539e00");
extern const char msgReadOperatorListAbort[] __asm__("s_09539d70");

int telCbHold() __asm__("FUN_084c2aa4");

int telCbHold()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->Hold(telProxyCb);
    else
        trace.info(msgHold);
    return 0;
}

int telCbResume() __asm__("FUN_084c2b08");

int telCbResume()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->Resume(telProxyCb);
    else
        trace.info(msgResume);
    return 0;
}

int telCbRH_Hold() __asm__("FUN_084c2b6c");

int telCbRH_Hold()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->RH_Hold(telProxyCb);
    else
        trace.info(msgRH_Hold);
    return 0;
}

int telCbRH_Accept() __asm__("FUN_084c2bd0");

int telCbRH_Accept()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->RH_Accept(telProxyCb);
    else
        trace.info(msgRH_Accept);
    return 0;
}

int telCbRH_Reject() __asm__("FUN_084c2c34");

int telCbRH_Reject()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->RH_Reject(telProxyCb);
    else
        trace.info(msgRH_Reject);
    return 0;
}

int telCbMPY_Swap() __asm__("FUN_084c2c98");

int telCbMPY_Swap()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->MPY_Swap(telProxyCb);
    else
        trace.info(msgMPY_Swap);
    return 0;
}

int telCbMPY_Conference() __asm__("FUN_084c2cfc");

int telCbMPY_Conference()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->MPY_Conference(telProxyCb);
    else
        trace.info(msgMPY_Conference);
    return 0;
}

int telCbMPY_Reject() __asm__("FUN_084c2d60");

int telCbMPY_Reject()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->MPY_Reject(telProxyCb);
    else
        trace.info(msgMPY_Reject);
    return 0;
}

int telCbMPY_Replace() __asm__("FUN_084c2dc4");

int telCbMPY_Replace()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->MPY_Replace(telProxyCb);
    else
        trace.info(msgMPY_Replace);
    return 0;
}

int telCbMPY_CallTransfer() __asm__("FUN_084c2eb4");

int telCbMPY_CallTransfer()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->MPY_CallTransfer(telProxyCb);
    else
        trace.info(msgMPY_CallTransfer);
    return 0;
}

int telCbAccept() __asm__("FUN_084c29b4");

int telCbAccept()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->Accept(telProxyCb);
    else
        trace.info(msgAccept);
    return 0;
}

int telCbGetPINCount() __asm__("FUN_084c2950");

int telCbGetPINCount()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->GetPINCount(telProxyCb);
    else
        trace.info(msgGetPINCount);
    return 0;
}

int telCbHangupAll() __asm__("FUN_084c2824");

int telCbHangupAll()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->HangupAll(telProxyCb);
    else
        trace.info(msgHangupAll);
    return 0;
}

int telCbSSCallBarringAbort() __asm__("FUN_084c26ac");

int telCbSSCallBarringAbort()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->SSCallBarringAbort();
    else
        trace.info(msgSSCallBarringAbort);
    return 0;
}

int telCbSelectNetworkOperatorAbort() __asm__("FUN_084c2648");

int telCbSelectNetworkOperatorAbort()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->SelectNetworkOperatorAbort();
    else
        trace.info(msgSelectNetworkOperatorAbort);
    return 0;
}

int telCbReadOperatorListAbort() __asm__("FUN_084c24f0");

int telCbReadOperatorListAbort()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb)
        telProxy->ReadOperatorListAbort();
    else
        trace.info(msgReadOperatorListAbort);
    return 0;
}

int telCbHangupId() __asm__("FUN_084c27a4");

int telCbHangupId()
{
    CHBTrace trace(&traceNoProxy);
    int id = 0;
    getParam(paramTableHangup, paramKeyHangup, &id);
    if (telProxy && telProxyCb)
        telProxy->HangupId(telProxyCb, id);
    else
        trace.info(msgHangupNoProxy);
    return 0;
}

int telCbReadOperatorListId() __asm__("FUN_084c2464");

int telCbReadOperatorListId()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb) {
        int id = -1;
        getParam(paramTableReadOperatorListId, paramKeyReadOperatorListId, &id);
        telProxy->ReadOperatorListId(telProxyCb, id);
    } else {
        trace.info(msgReadOperatorListIdNoProxy);
    }
    return 0;
}

int telCbMemoryDialId() __asm__("FUN_084c2a18");

int telCbMemoryDialId()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb) {
        int id = -1;
        getParam(paramTableMemoryDialId, paramKeyMemoryDialId, &id);
        telProxy->MemoryDialId(telProxyCb, id);
    } else {
        trace.info(msgMemoryDialIdNoProxy);
    }
    return 0;
}

int telCbMPY_SelectId() __asm__("FUN_084c2e28");

int telCbMPY_SelectId()
{
    CHBTrace trace(&traceNoProxy);
    if (telProxy && telProxyCb) {
        int id = -1;
        getParam(paramTableMPY_SelectId, paramKeyMPY_SelectId, &id);
        telProxy->MPY_SelectId(telProxyCb, id);
    } else {
        trace.info(msgMPY_SelectIdNoProxy);
    }
    return 0;
}

int telCbDial() __asm__("FUN_084c2710");

int telCbDial()
{
    CHBTrace trace(&traceNoProxy);
    CHBString number;
    getStringParam(paramTableDial, paramKeyDial, &number);
    if (telProxy && telProxyCb)
        telProxy->Dial(telProxyCb, number);
    else
        trace.info(msgDialNoProxy);
    return 0;
}
