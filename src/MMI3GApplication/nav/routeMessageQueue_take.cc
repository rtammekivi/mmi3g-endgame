/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CRouteMessageLock {
public:
    void lock() __asm__("FUN_082f1e98");
    void unlock() __asm__("FUN_082f1eac");
};

struct SRouteMessage;

extern CRouteMessageLock routeMessageLock __asm__("d_09cd8414");
extern SRouteMessage *pendingRouteMessage __asm__("d_09a32fc8");

SRouteMessage *takeRouteMessage() __asm__("FUN_082f1f8c");

SRouteMessage *takeRouteMessage()
{
    routeMessageLock.lock();
    SRouteMessage *message = pendingRouteMessage;
    pendingRouteMessage = 0;
    routeMessageLock.unlock();
    return message;
}

struct SNavCoreState {
    char m_state[40];
    int m_mode;
};

extern SNavCoreState navCoreState __asm__("d_09d22b60");

int navCoreLock() __asm__("FUN_08e88dc8");
int navCoreUnlock() __asm__("FUN_08e88de0");
int navCoreMode() __asm__("FUN_08ebcc2c");

int navCoreMode()
{
    navCoreLock();
    int mode = navCoreState.m_mode;
    navCoreUnlock();
    return mode;
}

class CNavCoreRecorder {
public:
    int position() __asm__("FUN_08ecd490");

private:
    int isClosed() __asm__("FUN_08ecc628");

    char m_recorder[680];
    int m_position;
};

int CNavCoreRecorder::position()
{
    if (isClosed())
        return -1;
    return m_position;
}
