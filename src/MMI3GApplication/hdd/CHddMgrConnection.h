#ifndef CHDDMGRCONNECTION_H
#define CHDDMGRCONNECTION_H

#pragma interface

#include "CHBTrace.h"
#include "CHddMgrResult.h"

class CConnectionHandler {
public:
    int m_path;
};

class CHddMgrConnection {
public:
    CHddMgrConnection(int path);
    ~CHddMgrConnection();
    int fd() __asm__("FUN_0853d258");

    int m_path;
    int m_index;
    int m_fd;
};

struct CHddMgrPoolEntry {
    int m_fd;
    int m_used;
};

struct CHBMutexData;

class CConnectionLostEvent {
public:
    explicit CConnectionLostEvent(int lost);
    ~CConnectionLostEvent();
    void send() __asm__("FUN_0853d47c");

private:
    int m_lost;
};

extern CHddMgrPoolEntry connectionPool[2] __asm__("d_09cdfc04");
extern int lostConnection __asm__("d_09a37a18");
extern CHBMutexData connectionMutex __asm__("d_09a37a1c");
extern const char s_devicePath[] __asm__("s_09553c04");

extern "C" int lockMutex(CHBMutexData *mutex) __asm__("FUN_0804c770");
extern "C" int unlockMutex(CHBMutexData *mutex) __asm__("FUN_0804bd28");
void openDevice(int path, int *fd) __asm__("FUN_0853d16c");
void getConnectionFD(int path, CHddMgrConnection &connection, int &error) __asm__("FUN_0853d5ec");
void fixConnection(int path, CHddMgrConnection &connection, int &error) __asm__("FUN_0853d49c");
int callDevctl(unsigned command, void *data, int size, int *info, const int &timeout, int fd,
               int &error) __asm__("FUN_0853d298");

#endif
