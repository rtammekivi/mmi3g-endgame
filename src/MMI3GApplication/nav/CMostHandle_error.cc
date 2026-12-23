/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#include "CHBFunctionMethod.h"

class CMostHandle {
public:
    int target() const { return m_target; }
    int session() const { return m_session; }
    unsigned long long key() const { return (unsigned long long)(unsigned)m_target << 32 | (unsigned)m_session; }

private:
    int m_target;
    int m_4;
    int m_session;
};

int sendFunctionError(CHBFunctionMethod *function, int target, unsigned char error, const CHBMessageStream &info)
    __asm__("FUN_08defd68");
int sendSessionError(CHBFunctionMethod *function, const CMostHandle &handle, unsigned char error, const CHBMessageStream &info)
    __asm__("FUN_08defdb4");

int sendSessionError(CHBFunctionMethod *function, const CMostHandle &handle, unsigned char error, const CHBMessageStream &info)
{
    int session = handle.session();
    int hasSession = session != -1 && session != 0xffff;
    if (hasSession) {
        unsigned long long key = handle.key();
        function->setSessionErrorCode(key, error);
        function->setSessionErrorInfo(key, info);
        return function->finishSession(key);
    }
    return sendFunctionError(function, handle.target(), error, info);
}
