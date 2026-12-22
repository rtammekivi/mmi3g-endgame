#ifndef CDSICONTROLLER_H
#define CDSICONTROLLER_H

#include "CHBString.h"

#pragma interface

class CDSIChannel {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual CHBString name();

    int id() __asm__("FUN_086ff0fc");
};

class CDSIStub {
public:
    const char *name() __asm__("FUN_086fcfd8");
    const char *interfaceName() __asm__("FUN_086fd11c");
    const char *version() __asm__("FUN_086fd3e8");
    CDSIChannel *channel() __asm__("FUN_086fd628");
    void setController(void *controller) __asm__("FUN_086fd5d8");
    int stop() __asm__("FUN_086fd578");
    short instance() __asm__("FUN_086fcf64");
    short type() __asm__("FUN_086fcf76");
};

class CDSIPointerList {
public:
    CDSIPointerList();
    CDSIPointerList(int grow);
    ~CDSIPointerList();
    void append(void *const &item) __asm__("FUN_0805f580");
    void remove(void *const &item) __asm__("FUN_0807bf28");
    void add(void *item) { append(item); }
    void drop(void *item) { remove(item); }
    int m_0[4];
};

class CDSINameList {
public:
    CDSINameList();
    ~CDSINameList();
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int m_count;
    int m_4[3];
};

class CDSIMutex {
public:
    CDSIMutex(int isRecursive, int isShared);
    ~CDSIMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");
    int m_0[2];
};

class CDSIService {
public:
    CDSIService();
    virtual ~CDSIService();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void createChannels();
    virtual void createAdapters(void *manifest);
    virtual int shellInstance();
    virtual void s10();
    virtual void s11();
    int m_4[26];
};

class CDSIStubListener {
public:
    CDSIStubListener();
    virtual ~CDSIStubListener();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    int m_4[26];
};

class CDSITimers {
public:
    CDSITimers();
    virtual ~CDSITimers();
    int m_4[4];
    void *m_defaultChannel;
};

class CDSIController : public CDSIService, public CDSIStubListener, public CDSITimers {
public:
    CDSIController();
    virtual ~CDSIController();
    void channelRemoved(CDSIChannel *channel) __asm__("FUN_086faef8");
    void channelAdded(CDSIChannel *channel) __asm__("FUN_086fab40");
    void stubRemoved(CDSIStub *stub) __asm__("FUN_086faf88");
    void requestStopComponent(const short &type, const int &instance) __asm__("FUN_086f9cb0");
    int hasStub(const char *name) __asm__("FUN_086f9b8c");
    CDSIStub *findStub(short type, short instance) __asm__("FUN_086f9c0c");

    const char *textSetting(const char *name, const char *fallback) __asm__("FUN_086f9580");
    int flagSetting(const char *name, int fallback) __asm__("FUN_086f9848");
    void start(void **manifest) __asm__("FUN_086fad4c");
    void addStub(CDSIStub *stub) __asm__("FUN_086fabd0");
    int isServiceEnabled(const CHBString &service) __asm__("FUN_086fa9d8");
    void readManifest() __asm__("FUN_086fa75c");
    void startShell() __asm__("FUN_086f9518");
    void connectChannels() __asm__("FUN_086f9fc8");
    int numberSetting(const char *name, int fallback) __asm__("FUN_086f97b8");

    CDSIPointerList m_stubs;
    CDSIPointerList m_channels;
    int m_autoResponses;
    int m_autoAttributes;
    int m_isStoppedOnUnexpected;
    int m_responseFilter;
    int m_hasStatistics;
    const char *m_channelFile;
    const char *m_serverAddress;
    int m_serverPort;
    CDSINameList m_names;
    CDSIMutex m_mutex;
};

#endif
