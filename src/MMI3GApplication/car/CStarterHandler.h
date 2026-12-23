#ifndef CSTARTERHANDLER_H
#define CSTARTERHANDLER_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084d14");

class CStarterBase {
public:
    CStarterBase();
    virtual ~CStarterBase();
    int m_4[3];
};

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *path, int flags) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int read(void *buf, int size, int timeout) __asm__("FUN_0808008c");
    int send(const void *msg, int size, int timeout) __asm__("FUN_0808017c");
    int devctl(unsigned cmd, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    int lastResult() __asm__("FUN_08082e10");
    int m_0[3];
};

struct SStarterMsg {
    int cmd;
    int package;
};

struct SStarterVersion {
    int coreMajor;
    int coreMinor;
    int configMajor;
    int configMinor;
};

struct SPackageInfo {
    int package;
    int state;
    char name[776];
};

class CPackageListener {
public:
    virtual ~CPackageListener();
    virtual void packageStateChanged(int package, int started);
    virtual int packageState(int package);
};

class CPackageListenerList {
public:
    CPackageListenerList();
    ~CPackageListenerList();
    CPackageListener **at(int i) __asm__("FUN_088dd2a8");
    void insert(int pos, int n, CPackageListener *const &l) __asm__("FUN_088dd40c");
    void append(CPackageListener *const &l) __asm__("FUN_088dd50c");
    unsigned count;
    int m_4;
    CPackageListener **data;
    CPackageListener *dflt;
};

class CPackageListenerMap {
public:
    CPackageListenerMap();
    ~CPackageListenerMap();
    int find(const int &package) __asm__("FUN_088ddb14");
    CPackageListenerList **valueAt(int index) __asm__("FUN_088dd3a4");
    int insert(const int &package, CPackageListenerList *const &list) __asm__("FUN_088ddf50");
    int m_last;
    int m_4[6];
};

class CStarterHandler : public CStarterBase {
public:
    CStarterHandler();
    virtual ~CStarterHandler();
    static CStarterHandler *getInstance() __asm__("FUN_088dd93c");
    static unsigned short startThread(const char *name) __asm__("FUN_088dd1ac");
    void setInstance() __asm__("FUN_088dd00c");
    void startPackage(int package) __asm__("FUN_088dd068");
    void stopPackage(int package) __asm__("FUN_088dd124");
    void checkPackageStates() __asm__("FUN_088ddb58");
    void addListener(CPackageListener *listener, int package) __asm__("FUN_088ddf8c");

    CIODevice channel;
    unsigned short m_thread;
    CPackageListenerMap listeners;
    int m_packageCount;
};

#endif
