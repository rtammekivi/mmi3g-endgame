/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHddMgrConnectionC1Ei=0x0853d218 _ZN17CHddMgrConnectionD1Ev=0x0853d230 _ZN20CConnectionLostEventC1Ei=0x08533854 _ZN20CConnectionLostEventD1Ev=0x08533876 */
#include "CHddMgrConnection.h"

extern "C" int hbTimerTimeout(int clock, int flags, const void *event, const unsigned long long *time,
                              unsigned long long *remaining) __asm__("FUN_0804d0bc");
extern "C" int hbDevctl(int fd, unsigned command, void *data, int size, int *info) __asm__("FUN_0804acdc");

extern const CHBTraceInfo traceCallDevctl __asm__("d_09cdfc50");
extern const CHBTraceInfo traceGetConnection __asm__("d_09cdfc38");
extern const CHBTraceInfo traceFixConnection __asm__("d_09cdfc14");
extern const char s_timerFailed[] __asm__("s_09553ca8");
extern const char s_timedOut[] __asm__("s_09553ce0");
extern const char s_failed[] __asm__("s_09553cec");
extern const char s_devctlFailed[] __asm__("s_09553cf4");
extern const char s_wrongUse[] __asm__("s_09553d1c");
extern const char s_openFailed[] __asm__("s_09553d48");
extern const char s_openSucceeded[] __asm__("s_09553d80");
extern const char s_noConnection[] __asm__("s_09553dc0");

int callDevctl(unsigned command, void *data, int size, int *info, const int &timeout, int fd, int &error)
{
    unsigned long long time = (long long)timeout * 1000000;
    if (hbTimerTimeout(2, 80, 0, &time, 0) == -1) {
        CHBTrace trace(&traceCallDevctl);
        trace.error(s_timerFailed, command);
    }
    int result = hbDevctl(fd, command, data, size, info);
    switch (result) {
    case 0:
        error = 0;
        break;
    case 1:
        error = 3;
        break;
    case 22:
        error = 4;
        break;
    default:
        error = 5;
        break;
    }
    if (result != 0) {
        CHBTrace trace(&traceCallDevctl);
        trace.warning(s_devctlFailed, command, result == 260 ? s_timedOut : s_failed, result);
    }
    return result;
}

void fixConnection(int path, CHddMgrConnection &connection, int &error)
{
    CHBTrace trace(&traceFixConnection);
    if ((unsigned)connection.m_index > 1) {
        trace.error(s_wrongUse);
        return;
    }
    lockMutex(&connectionMutex);
    if (lostConnection != -1) {
        connectionPool[connection.m_index].m_fd = -1;
        connectionPool[connection.m_index].m_used = 0;
        connection.m_index = -1;
    }
    unlockMutex(&connectionMutex);
    if (connection.m_index == -1) {
        error = 1;
        return;
    }
    openDevice(path, &connection.m_fd);
    lockMutex(&connectionMutex);
    connectionPool[connection.m_index].m_fd = connection.m_fd;
    if (connection.m_fd == -1) {
        if (lostConnection == -1) {
            lostConnection = connection.m_index;
            trace.warning(s_openFailed, s_devicePath);
            CConnectionLostEvent event(1);
            event.send();
        }
        connectionPool[connection.m_index].m_used = 0;
        connection.m_index = -1;
    }
    unlockMutex(&connectionMutex);
    if (connection.m_index == -1)
        error = 1;
}

void getConnectionFD(const int path, CHddMgrConnection &connection, int &error)
{
    connection.m_index = -1;
    connection.m_fd = -1;
    lockMutex(&connectionMutex);
    if (lostConnection >= 0) {
        if (connectionPool[lostConnection].m_used == 0) {
            connectionPool[lostConnection].m_used = 1;
            unlockMutex(&connectionMutex);
            openDevice(path, &connection.m_fd);
            lockMutex(&connectionMutex);
            if (connection.m_fd >= 0) {
                CHBTrace trace(&traceGetConnection);
                connectionPool[lostConnection].m_fd = connection.m_fd;
                connection.m_index = lostConnection;
                lostConnection = -1;
                trace.warning(s_openSucceeded, s_devicePath);
                CConnectionLostEvent event(0);
                event.send();
            } else {
                connectionPool[lostConnection].m_used = 0;
                error = 1;
            }
            unlockMutex(&connectionMutex);
        } else {
            unlockMutex(&connectionMutex);
        }
        if (connection.m_index == -1)
            error = 1;
        return;
    }
    for (int i = 0; i <= 1; i++) {
        if (connectionPool[i].m_used == 0) {
            connection.m_index = i;
            if (connectionPool[i].m_fd >= 0) {
                connection.m_fd = connectionPool[i].m_fd;
                connectionPool[i].m_used = 1;
                break;
            }
        }
    }
    if (connection.m_fd == -1 && connection.m_index != -1)
        connectionPool[connection.m_index].m_used = 1;
    unlockMutex(&connectionMutex);
    if (connection.m_fd == -1) {
        CHBTrace trace(&traceGetConnection);
        if (connection.m_index != -1) {
            openDevice(path, &connection.m_fd);
            lockMutex(&connectionMutex);
            connectionPool[connection.m_index].m_fd = connection.m_fd;
            if (connection.m_fd == -1) {
                connectionPool[connection.m_index].m_used = 0;
                connection.m_index = -1;
                if (lostConnection < 0) {
                    lostConnection = connection.m_index;
                    trace.warning(s_openFailed, s_devicePath);
                    CConnectionLostEvent event(1);
                    event.send();
                }
                error = 1;
            }
            unlockMutex(&connectionMutex);
        } else {
            trace.error(s_noConnection);
            error = 5;
        }
    }
}

static inline int isFinal(int result)
{
    return result == 0 || result == 1 || result == 22;
}

void hddMgrDeviceControl(CConnectionHandler *handler, unsigned command, void *data, int size, int *info, int timeout,
                         CTimeoutHandler &timer, int &error)
{
    CHddMgrConnection connection(handler->m_path);
    if (!timer.isTimeLeft()) {
        error = 5;
        return;
    }
    getConnectionFD(handler->m_path, connection, error);
    if (connection.fd() == -1)
        return;
    int tries = 0;
    do {
        if (!timer.isTimeLeft(timeout)) {
            error = 5;
            return;
        }
        if (isFinal(callDevctl(command, data, size, info, (int)timeout, connection.fd(), error)))
            return;
        tries++;
    } while (tries <= 2);
    fixConnection(handler->m_path, connection, error);
    if (connection.fd() == -1)
        return;
    int retries = 0;
    do {
        if (!timer.isTimeLeft(timeout)) {
            error = 5;
            break;
        }
        if (isFinal(callDevctl(command, data, size, info, (int)timeout, connection.fd(), error)))
            break;
        retries++;
    } while (retries <= 2);
}
