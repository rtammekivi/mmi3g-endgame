/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBFunctionWindowMethod.h"

extern const CHBTraceInfo traceStartAck __asm__("d_09d83668");
extern const char sCouldnTReadSenderhandle[] __asm__("s_099efb58");
extern const char sSessionNotFoundWithinTheMap[] __asm__("s_099efb34");

enum { SUPPORTS_STARTACK = 256 };
enum { OPTYPE_STARTACK = 8 };
enum { EVENT_STARTACK = 11 };

class CHBFunctionMethodUnclassified : public CHBFunctionWindowMethod {
public:
    void readSTARTACKMessage(CHBMessageStream *stream, int receiver) __asm__("FUN_0923fe4c");
};

void CHBFunctionMethodUnclassified::readSTARTACKMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceStartAck);
    if (supports(SUPPORTS_STARTACK)) {
        CHBParaTag sender(0);
        int isRead = sender.read(stream, 0);
        unsigned short handle = sender.value();
        if (isRead && isCompletelyRead(stream)) {
            long long id = sessionHandle(handle, receiver);
            if (hasSession(id))
                sendProcessing(EVENT_STARTACK, receiver, id);
            else
                trace.warning(sSessionNotFoundWithinTheMap);
        } else {
            sendLengthError(receiver);
        }
    } else {
        CHBParaTag sender(0);
        if (!sender.read(stream, 0)) {
            trace.error(sCouldnTReadSenderhandle);
            return;
        }
        long long id = sessionHandle(sender.value(), receiver);
        if (hasSession(id)) {
            setError(id, ERROR_OPTYPE_NOT_AVAILABLE);
            CHBMessageStream info;
            unsigned char opType = OPTYPE_STARTACK;
            info.writeByte(opType);
            setErrorInfo(id, info);
            sendError(id);
            deleteSession(id);
        }
    }
}
