/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include <errno.h>
extern "C" int MsgSend(int connection, const void *message, int size, void *reply, int replySize);

class CHBConnection {
public:
    int send(const void *message, int size, void *reply, int replySize) __asm__("FUN_0805755c");

private:
    int m_connection;
};

int CHBConnection::send(const void *message, int size, void *reply, int replySize)
{
    int result;
    do {
        result = MsgSend(m_connection, message, size, reply, replySize);
    } while (result == -1 && errno == EINTR);
    return result;
}
