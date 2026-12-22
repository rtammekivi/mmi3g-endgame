#ifndef CSGBROWSERIMPL_H
#define CSGBROWSERIMPL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBJobThread.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceTimer __asm__("d_09cd9784");
extern const CHBTraceInfo traceNet __asm__("d_09cd979c");
extern const CHBTraceInfo traceEvent __asm__("d_09cd97b4");
extern const CHBTraceInfo traceJob __asm__("d_09cd97c0");
extern const CHBTraceInfo traceDevCtrl __asm__("d_09cd97cc");
extern const CHBJobId noJob __asm__("d_09d0ad54");
extern const char s_file[] __asm__("s_094e852c");
extern const char s_true[] __asm__("s_094e8a24");
extern const char s_false[] __asm__("s_094e8a2c");
extern const char s_unknown[] __asm__("s_094e896c");

void *operator new(unsigned size) __asm__("FUN_0807e738");

class CHBMutexGuard {
public:
    CHBMutexGuard(CHBMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CHBMutexGuard() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

struct CBrowserConnectRequest {
    int m_descriptor;
    int m_4[3];
};

template <class T> class CHBList {
public:
    CHBList();
    ~CHBList();
    int count() const { return m_count; }
    T &at(int i) __asm__("FUN_0839e12c");
    void resize(int n, const T &fill) __asm__("FUN_0806de7c");
    void remove(int from, int to) __asm__("FUN_0839e788");
    void clear() __asm__("FUN_0839e9d0");

private:
    int m_count;
    int m_4;
    T *m_items;
    T m_default;
};

class CBrowserJobThread {
public:
    CBrowserJobThread(const char *name, int suspended);
    ~CBrowserJobThread();
    int join() __asm__("FUN_08c7795c");
    CHBJobId execute(CHBJob *job) __asm__("FUN_08305dac");
    void cancelAll() __asm__("FUN_08c779f8");

private:
    int m_0[10];
};

class CHBTimerHandler {
public:
    CHBTimerHandler();
    virtual ~CHBTimerHandler();
    virtual void onTimer() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerHandler *handler);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

class CBrowserError {
public:
    CBrowserError(const CBrowserError &error);
    ~CBrowserError();

    int m_0;
    int m_code;
};

class CBrowserHttpStatus {
public:
    ~CBrowserHttpStatus();

    int m_0;
    int m_code;
};

struct CBrowserErrorArgument {
    CBrowserError get() const __asm__("FUN_083a543c");
};

struct CBrowserHttpStatusArgument {
    CBrowserHttpStatus get() const __asm__("FUN_08397bb4");
};

struct CBrowserPreferencesArgument {
    int get() const __asm__("FUN_083a426c");
};

struct CBrowserStringArgument {
    CHBString get() const __asm__("FUN_08397b48");
    int m_0;
};

struct CBrowserEvent {
    char m_0[20];
};

struct CBrowserErrorEvent : CBrowserEvent {
    CBrowserErrorArgument m_error;
};

struct CBrowserHttpStatusEvent : CBrowserEvent {
    CBrowserHttpStatusArgument m_status;
};

struct CBrowserPreferencesEvent : CBrowserEvent {
    CBrowserPreferencesArgument m_result;
};

struct CBrowserTimerData {
    enum { Start, Stop };

    int m_command;
    int m_duration;
};

struct CBrowserTimerEvent : CBrowserEvent {
    const CBrowserTimerData &data() const { return m_data; }

    CBrowserTimerData m_data;
};

struct CBrowserNetConnectEvent : CBrowserEvent {
    int m_descriptor;
    int m_address;
};

struct CBrowserCanOpenWndData {
    CBrowserStringArgument m_role;
    int m_open;
    int m_width;
    int m_height;
};

struct CBrowserCanOpenWndEvent : CBrowserEvent {
    const CBrowserCanOpenWndData &data() const { return m_data; }

    CBrowserCanOpenWndData m_data;
};

struct CBrowserMsg {
    char m_0[12];
};

struct CBrowserTimerMsg : CBrowserMsg {
    CBrowserTimerMsg(int kind, int a, int b);
    int m_12[2];
};

struct CBrowserWindowMsg : CBrowserMsg {
    CBrowserWindowMsg(int kind, int a, int b);
    int m_12[2];
};

struct CBrowserCanOpenWndMsg : CBrowserMsg {
    CBrowserCanOpenWndMsg(int kind, int open, int width, int height);
    int m_12[3];
};

class CBrowserWindowSet {
public:
    CBrowserWindowSet(const CBrowserWindowSet &other);
    ~CBrowserWindowSet();

private:
    int m_0[18];
};

struct CBrowserNewWindowMsg : CBrowserMsg {
    CBrowserNewWindowMsg(int kind, int width, int height, int cid, const CBrowserWindowSet &settings);
    int m_12[21];
};

struct CBrowserInitParams {
    char m_0[176];
    int m_hasHomeUrl;
    char m_180[240];
    CHBString m_homeUrl;
};

class CBrowserFontList {
public:
    int count() const __asm__("FUN_08f6f574");
    CHBString family(int i) const __asm__("FUN_08f6f6ac");
    CHBString font(int i) const __asm__("FUN_08f6f65c");
};

class CBrowserProxyList;

struct CBrowserInitMsg : CBrowserMsg {
    CBrowserInitMsg(int kind, const int &width, const int &height, const int &cid, const CBrowserInitParams &params,
                    const CBrowserFontList &fonts, const CBrowserProxyList &proxies, const int &memorySize,
                    const int &scrollbar, const int &skinIndex, const int &memHandling, const int &screenWidth,
                    const int &screenHeight);
    char m_12[820];
};

class CBrowserQueue {
public:
    CBrowserQueue();
    void post(int priority, CBrowserMsg *msg) __asm__("FUN_083a8860");
    int hasTimerMsg() __asm__("FUN_083a8774");

private:
    int m_0[4];
};

class CBrowserQueuePtr {
public:
    CBrowserQueuePtr(CBrowserQueue *queue);
    ~CBrowserQueuePtr();
    CBrowserQueuePtr &operator=(const CBrowserQueuePtr &other) __asm__("FUN_0839eedc");
    CBrowserQueue *operator->() const __asm__("FUN_0839b3e4");

private:
    int m_0;
};

class CBrowserWindowCallback {
public:
    CBrowserWindowCallback(CBrowserQueuePtr &queue);
    ~CBrowserWindowCallback();

private:
    int m_0;
};

class CBrowserWindowManager {
public:
    CBrowserWindowManager();
    void openWindow(const CHBString &role, int width, int height, int cid,
                    const CBrowserWindowCallback &callback) __asm__("FUN_083aa5e8");
    int window(int index) __asm__("FUN_083aa308");
    void closeAll() __asm__("FUN_083aa37c");

private:
    int m_0[6];
};

class CBrowserWindowManagerPtr {
public:
    CBrowserWindowManagerPtr(CBrowserWindowManager *manager);
    ~CBrowserWindowManagerPtr();
    CBrowserWindowManagerPtr &operator=(const CBrowserWindowManagerPtr &other) __asm__("FUN_0839e24c");
    CBrowserWindowManager *operator->() const __asm__("FUN_0839c0b0");

private:
    int m_0;
};

class CHBEZPlusNetReadJob : public CHBJob {
public:
    CHBEZPlusNetReadJob(CHBList<int> &descriptors, CHBMutex &mutex, int impl, CBrowserJobThread *thread, int timeout);
    virtual int execute();
    int m_40[6];
};

class CHBEZPlusNetConnectJob : public CHBJob {
public:
    CHBEZPlusNetConnectJob(CHBList<CBrowserConnectRequest> &requests, CHBMutex &mutex, int address);
    virtual int execute();
    int m_40[3];
};

class CBrowserObserver {
public:
    CBrowserObserver();

private:
    int m_0[16];
};

class CBrowserObserverPtr {
public:
    CBrowserObserverPtr(CBrowserObserver *observer);
    ~CBrowserObserverPtr();
    CBrowserObserverPtr &operator=(const CBrowserObserverPtr &other) __asm__("FUN_0839e34c");

private:
    int m_0;
};

class CBrowserMemPool {
public:
    CBrowserMemPool();

private:
    int m_0[26];
};

class CBrowserMemoryPtr {
public:
    CBrowserMemoryPtr(CBrowserMemPool *pool);
    ~CBrowserMemoryPtr();
    CBrowserMemoryPtr &operator=(const CBrowserMemoryPtr &other) __asm__("FUN_0839e44c");

private:
    int m_0;
};

template <int Event> class CBrowserEventHandler {
public:
    CBrowserEventHandler();
    virtual ~CBrowserEventHandler();
    virtual void handle(const CBrowserEvent &event) = 0;
    static void attach(CBrowserEventHandler *handler);
    static void detach(CBrowserEventHandler *handler);

private:
    int m_4[3];
};

class CConsoleClient {
public:
    CConsoleClient();
    virtual ~CConsoleClient();

private:
    int m_4[4];
};

class CSGBrowserInterface {
public:
    CSGBrowserInterface();
    virtual ~CSGBrowserInterface();
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void onError(const CBrowserError &error) = 0;
    virtual void onHttpStatus(const CBrowserHttpStatus &status) = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void onPreferencesSet(const int &result) = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;

private:
    int m_4[32];
};

class CSGBrowserImpl : public CSGBrowserInterface,
                       public CConsoleClient,
                       public CBrowserEventHandler<1>,
                       public CBrowserEventHandler<2>,
                       public CBrowserEventHandler<3>,
                       public CBrowserEventHandler<4>,
                       public CBrowserEventHandler<5>,
                       public CBrowserEventHandler<6>,
                       public CBrowserEventHandler<7>,
                       public CBrowserEventHandler<8>,
                       public CBrowserEventHandler<9>,
                       public CBrowserEventHandler<10>,
                       public CBrowserEventHandler<11>,
                       public CBrowserEventHandler<12>,
                       public CBrowserEventHandler<13>,
                       public CBrowserEventHandler<14>,
                       public CBrowserEventHandler<15>,
                       public CBrowserEventHandler<16>,
                       public CBrowserEventHandler<17>,
                       public CBrowserEventHandler<18>,
                       public CBrowserEventHandler<19>,
                       public CBrowserEventHandler<20>,
                       public CBrowserEventHandler<21>,
                       public CBrowserEventHandler<22>,
                       public CBrowserEventHandler<23>,
                       public CBrowserEventHandler<24>,
                       public CBrowserEventHandler<25>,
                       public CBrowserEventHandler<26>,
                       public CBrowserEventHandler<27>,
                       public CBrowserEventHandler<28>,
                       public CBrowserEventHandler<29>,
                       public CBrowserEventHandler<30>,
                       public CBrowserEventHandler<31>,
                       public CBrowserEventHandler<32>,
                       public CBrowserEventHandler<33>,
                       public CBrowserEventHandler<34>,
                       public CBrowserEventHandler<35>,
                       public CBrowserEventHandler<36>,
                       public CBrowserEventHandler<37>,
                       public CBrowserEventHandler<38>,
                       public CBrowserEventHandler<39>,
                       public CBrowserEventHandler<40>,
                       public CBrowserEventHandler<41>,
                       public CBrowserEventHandler<42>,
                       public CBrowserEventHandler<43>,
                       public CBrowserEventHandler<44>,
                       public CBrowserEventHandler<45>,
                       public CBrowserEventHandler<46>,
                       public CBrowserEventHandler<47>,
                       public CBrowserEventHandler<48>,
                       public CBrowserEventHandler<49>,
                       public CBrowserEventHandler<50>,
                       public CHBTimerHandler {
public:
    CSGBrowserImpl();
    virtual ~CSGBrowserImpl();
    void processEvent(const CBrowserPreferencesEvent &event) __asm__("FUN_08398984");
    void processEvent(const CBrowserErrorEvent &event) __asm__("FUN_08398f20");
    void processEvent(const CBrowserHttpStatusEvent &event) __asm__("FUN_08399088");
    void processEvent(const CBrowserTimerEvent &event) __asm__("FUN_0839b590");
    void processEvent(const CBrowserNetConnectEvent &event) __asm__("FUN_0839ea1c");
    void processEvent(const CBrowserCanOpenWndEvent &event) __asm__("FUN_0839ef70");
    void processNetRead() __asm__("FUN_0839e4e8");
    void executeDnsJob(CHBJob *job) __asm__("FUN_083993f0");
    void initBrowser(const int &width, const int &height, const int &cid, const CBrowserInitParams &params,
                     const CBrowserFontList &fonts, const CBrowserProxyList &proxies, const int &memorySize,
                     const int &scrollbar, const int &skinIndex, const int &memHandling, const int &screenWidth,
                     const int &screenHeight) __asm__("FUN_0839b978");
    void restartBrowser() __asm__("FUN_0839ec78");
    void newWindow(const CHBString &role, const int &width, const int &height, const int &cid,
                   const CBrowserWindowSet &settings) __asm__("FUN_0839f0c8");
    CHBString errorName(CBrowserError error) __asm__("FUN_08398a88");

private:
    CSGBrowserImpl *self() __asm__("FUN_08397bfc");

    int m_impl;
    CBrowserQueuePtr m_queue;
    unsigned short m_workerThread;
    CHBTimer m_timer;
    CBrowserWindowManagerPtr m_windows;
    CHBString m_homeUrl;
    CBrowserJobThread *m_dnsThread;
    CBrowserJobThread *m_netReadThread;
    CHBList<int> m_readDescriptors;
    CHBMutex m_readMutex;
    CHBList<CBrowserConnectRequest> m_connectRequests;
    CHBMutex m_connectMutex;
    CBrowserJobThread *m_netConnectThread;
    CBrowserObserverPtr m_observer;
    CBrowserMemoryPtr m_memory;
};

#endif
