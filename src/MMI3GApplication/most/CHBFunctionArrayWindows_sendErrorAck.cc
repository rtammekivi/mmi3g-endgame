/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#include "CHBFunctionArrayWindows.h"

void CHBFunctionDynArrayIns::sendErrorAck(long long handle, int code, const CHBMessageStream &info)
{
    setError(handle, code);
    setErrorInfo(handle, info);
    endSession(handle);
}

void CHBFunctionDestroyArrayWindow::sendErrorAck(long long handle, int code, const CHBMessageStream &info)
{
    setError(handle, code);
    setErrorInfo(handle, info);
    endSession(handle);
}

void CHBFunctionCreateArrayWindow::sendErrorAck(long long handle, int code, const CHBMessageStream &info)
{
    setError(handle, code);
    setErrorInfo(handle, info);
    endSession(handle);
}
