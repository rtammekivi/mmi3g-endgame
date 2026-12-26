/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceSend __asm__("d_09d8351c");
extern const char s_send[] __asm__("s_099e7398");
extern const char s_freeErr[] __asm__("s_099e73c8");
extern const char s_createErr[] __asm__("s_099e7410");

class CspeechhmiReader {
public:
    int createStruct(const char *msg, void **handle) __asm__("FUN_089eafd8");
    int sendStruct(void *handle, int flag) __asm__("FUN_089eb9f4");
    int freeStruct(void *handle) __asm__("FUN_089eb074");
    int onSendMessageToSSS(const CHBString &msg) __asm__("FUN_09229394");
};

int CspeechhmiReader::onSendMessageToSSS(const CHBString &msg)
{
    CHBTrace trace(&traceSend);
    trace.info(s_send, msg.c_str());
    void *handle = 0;
    int result = 0;
    if (createStruct(msg.c_str(), &handle) == 0 && handle != 0) {
        if (sendStruct(handle, 0) == 0)
            result = 1;
        if (freeStruct(handle) != 0) {
            trace.error(s_freeErr);
            result = 1;
        }
    } else {
        trace.error(s_createErr);
        result = 1;
    }
    return result;
}
