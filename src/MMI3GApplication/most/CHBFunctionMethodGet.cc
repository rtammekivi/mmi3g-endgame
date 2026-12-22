/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#include "CHBFunctionPropSingle.h"

class CHBFunctionMethod : public CHBFunctionBase {
public:
    void processGet(CHBMessageStream *stream, int receiver) __asm__("FUN_0923fdc8");

private:
    void sendValues(int opType, int receiver, long long range) __asm__("FUN_080ad074");
    void sendErrorInfo(int code, const void *info, int receiver, CHBMessageStream *stream) __asm__("FUN_0809a154");
};

void CHBFunctionMethod::processGet(CHBMessageStream *stream, int receiver)
{
    if (supports(1)) {
        if (isCompletelyRead(stream))
            sendValues(6, receiver, -1);
        else
            sendLengthError(receiver);
    } else {
        sendErrorInfo(4, 0, receiver, stream);
    }
}
