#ifndef CBTHSBASE_H
#define CBTHSBASE_H

#pragma interface

#include "CHBString.h"

class CtemicscpApi;
class CBthsBase;

class CtemicBthsApi {
public:
    CtemicBthsApi(const char *threadName, const char *connection, const char *name);
    void close() __asm__("FUN_089eb7e8");
    void open(int connectionType, void *listeners) __asm__("FUN_08fccc98");

    virtual ~CtemicBthsApi();
    virtual int request2();
    virtual int request3();
    virtual int request4();
    virtual int request5();
    virtual int request6();
    virtual int request7();
    virtual int request8();
    virtual int request9();
    virtual int request10();
    virtual int request11();
    virtual int request12();
    virtual int request13();
    virtual int request14();
    virtual int request15();
    virtual int request16();
    virtual int request17();
    virtual int request18();
    virtual int request19();
    virtual int request20();
    virtual int request21();
    virtual int request22();
    virtual int request23();
    virtual int request24();
    virtual int request25();
    virtual int request26();
    virtual int request27();
    virtual int request28();
    virtual int request29();
    virtual int request30();
    virtual int request31();
    virtual int request32();
    virtual int request33(const char *device, int index, int mode, int client);
    virtual int request34();
    virtual int request35();
    virtual int request36(const char *device, int index, int mode, int client);
    virtual int request37();
    virtual int request38();
    virtual int request39();
    virtual int request40();
    virtual int request41();
    virtual int request42(const char *number, int type, int index, int mode, int client);
    virtual int request43();
    virtual int request44(const char *code, const char *name, const char *shortName, int state, int mode, int client);
    virtual int request45();
    virtual int request46();
    virtual int request47();
    virtual int request48();
    virtual int request49();
    virtual int request50();
    virtual int request51();
    virtual int request52();
    virtual int request53();
    virtual int request54();
    virtual int request55();
    virtual int request56();
    virtual int request57();
    virtual int request58();
    virtual int request59();
    virtual int request60();
    virtual int request61();
    virtual int request62();
    virtual int request63();
    virtual int request64();
    virtual int request65();
    virtual int request66();
    virtual int request67();
    virtual int request68();
    virtual int request69();
    virtual int request70();
    virtual int request71();
    virtual int request72();
    virtual int request73();
    virtual int request74();
    virtual int request75();
    virtual int request76();
    virtual int request77();
    virtual int request78();
    virtual int request79();
    virtual int request80();
    virtual int request81();
    virtual int request82();
    virtual int request83();
    virtual int request84();
    virtual int request85();
    virtual int request86(CHBString number, int type, int mode, int client);
    virtual int request87();
    virtual int request88();
    virtual int request89();
    virtual int request90(const char *number, int type, int index, int mode, int client);
    virtual int request91();
    virtual int request92();
    virtual int request93();
    virtual int request94();
    virtual int request95();
    virtual int request96();
    virtual int request97(int first, int second, int mode, int client);
    virtual int request98();
    virtual int request99();
    virtual int request100();
    virtual int request101();
    virtual int request102();
    virtual int request103(int id, int type, int mode, int client);
    virtual int request104();
    virtual int request105();
    virtual int request106();
    virtual int request107(int id, int type, int count, int mode, int client);
    virtual int request108();
    virtual int request109(int id, int type, int count, int first, int second, int mode, int client);
    virtual int request110();
    virtual int request111();
    virtual int request112();
    virtual int request113(int id, int type, int first, int second, int mode, int client);

private:
    int m_4[38];
};

class CtemicBthsCtrlApi {
public:
    CtemicBthsCtrlApi(const char *threadName, const char *name, int connectionType);
    void setPriority(int priority) __asm__("FUN_089ec378");
    int connectionType() __asm__("FUN_089eace0");

    virtual ~CtemicBthsCtrlApi();
    virtual void request2();
    virtual void request3();
    virtual void request4();
    virtual void request5();
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual const char *const *getBthsList(int *count);
    virtual void setFBlock(const char *name);
    virtual void request13();
    virtual int sendStringArray(const char *const *strings);
    virtual void open();

private:
    int m_4[49];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void operator delete(void *p) __asm__("FUN_0807e414");
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_active != 0; }

private:
    int m_0[3];
    int m_active;
};

class CHBSemaphore {
public:
    CHBSemaphore(int count, int shared);
    ~CHBSemaphore();

private:
    int m_0[8];
};

class CBthsListeners {
public:
    CBthsListeners();
    ~CBthsListeners();
    void append(CBthsBase *const &listener) __asm__("FUN_08fbd124");

private:
    int m_0[4];
};

class CBthsNotifications {
public:
    CBthsNotifications();
    virtual int notify0();
    virtual int notify1();
    virtual int notify2();
    virtual int notify3();
    virtual int notify4();
    virtual int notify5();
    virtual int notify6();
    virtual int notify7();
    virtual int notify8();
    virtual int notify9();
    virtual int notify10();
    virtual int notify11();
    virtual int notify12();
    virtual int notify13();
    virtual int notify14();
    virtual int notify15();
    virtual int notify16();
    virtual int notify17();
    virtual int notify18();
    virtual int notify19();
    virtual int notify20();
    virtual int notify21();
    virtual int notify22();
    virtual int notify23();
    virtual int notify24();
    virtual int notify25();
    virtual int notify26();
    virtual int notify27();
    virtual int notify28();
    virtual int notify29();
    virtual int notify30();
    virtual int notify31();
    virtual int notify32();
    virtual int notify33();
    virtual int notify34();
    virtual int notify35();
    virtual int notify36();
    virtual int notify37();
    virtual int notify38();
    virtual int notify39();
    virtual int notify40();
    virtual int notify41();
    virtual int notify42();
    virtual int notify43();
    virtual int notify44();
    virtual int notify45();
    virtual int notify46();
    virtual int notify47();
    virtual int notify48();
    virtual int notify49();
    virtual int notify50();
    virtual int notify51();
    virtual int notify52();
    virtual int notify53();
    virtual int notify54();
    virtual int notify55();
    virtual int notify56();
    virtual int notify57();
    virtual int notify58();
    virtual int notify59();
    virtual int notify60();
    virtual int notify61();
    virtual int notify62();
    virtual int notify63();
    virtual int notify64();
    virtual int notify65();
    virtual int notify66();
    virtual int notify67();
    virtual int notify68();
    virtual int notify69();
    virtual int notify70();
    virtual int notify71();
    virtual int notify72();
    virtual int notify73();
    virtual int notify74();
    virtual int notify75();
    virtual int notify76();
    virtual int notify77();
    virtual int notify78();
    virtual int notify79();
    virtual int notify80();
    virtual int notify81();
    virtual int notify82();
    virtual int notify83();
    virtual int notify84();
    virtual int notify85();
    virtual int notify86();
    virtual int notify87();
    virtual int notify88();
    virtual int notify89();
    virtual int notify90();
    virtual int notify91();
    virtual int notify92();
    virtual int notify93();
    virtual int notify94();
    virtual int notify95();
    virtual int notify96();
    virtual int notify97();
    virtual int notify98();
    virtual int notify99();
    virtual int notify100();
};

class CBthsBase : public CBthsNotifications, public CHBTimerListener {
public:
    CBthsBase();
    CBthsBase(int enabled);
    virtual ~CBthsBase();
    virtual void processEvent() __asm__("FUN_08fbb8d4");
    void operator delete(void *p) __asm__("FUN_0807e414");

    int setBthsInstance(int instance, const CHBString &fblock) __asm__("FUN_08fbb990");
    int requestDeviceState(int client) __asm__("FUN_08fbbd92");
    int requestPairingState(int client) __asm__("FUN_08fbbe16");
    int requestNetworkName(int client) __asm__("FUN_08fbbe70");
    int requestCallState(int client) __asm__("FUN_08fbbf42");
    int requestMessageState(int id, int client) __asm__("FUN_08fbc2d2");
    int requestDial(int client) __asm__("FUN_08fbc764");
    int requestPhonebookState(int client) __asm__("FUN_08fbc7f2");
    int requestAudioState(int a, int b, int c, int d, int e, int f, int client) __asm__("FUN_08fbc904");
    int requestServiceCode(int id, int type, int client) __asm__("FUN_08fbca1a");
    int requestServiceState(int id, int client) __asm__("FUN_08fbca4e");
    int requestMessageList(int id, int type, int count, int client) __asm__("FUN_08fbca88");

protected:
    int createApi(const char *const *names, unsigned count) __asm__("FUN_08fbb65c");
    void updateFBlockAssignment() __asm__("FUN_08fbb500");

    unsigned char m_instance;
    int m_enabled;
    CtemicBthsCtrlApi *m_ctrlApi;
    CtemicBthsApi *m_api;
    CHBTimer *m_timer;
    CHBSemaphore m_lock;
    CHBString m_fblock;
    CHBString m_connection;
    CHBString m_remote;
    CBthsListeners m_listeners;
};

extern CBthsBase *bthsInstance __asm__("d_09a5c970");

#endif
