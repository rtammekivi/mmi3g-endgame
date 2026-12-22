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
    int m_4;
};

template <class T> class CHBList {
public:
    int count() const { return m_count; }
    T &at(int i) __asm__("FUN_0839e12c");
    void resize(int n, const T &fill) __asm__("FUN_0806de7c");
    void remove(int from, int to) __asm__("FUN_0839e788");
    void clear() __asm__("FUN_0839e9d0");

private:
    int m_count;
    int m_4;
    T *m_items;
    int m_12;
};

class CBrowserJobThread {
public:
    CBrowserJobThread(const char *name, int suspended);
    CHBJobId execute(CHBJob *job) __asm__("FUN_08305dac");
    void cancelAll() __asm__("FUN_08c779f8");

private:
    int m_0[10];
};

class CHBTimer {
public:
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
    void post(int priority, CBrowserMsg *msg) __asm__("FUN_083a8860");
    int hasTimerMsg() __asm__("FUN_083a8774");
};

class CBrowserQueuePtr {
public:
    CBrowserQueue *operator->() const __asm__("FUN_0839b3e4");

private:
    int m_0[2];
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
    void openWindow(const CHBString &role, int width, int height, int cid,
                    const CBrowserWindowCallback &callback) __asm__("FUN_083aa5e8");
    int window(int index) __asm__("FUN_083aa308");
    void closeAll() __asm__("FUN_083aa37c");
};

class CBrowserWindowManagerPtr {
public:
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

class CSGBrowserImpl {
public:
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

    virtual void vf0() = 0;
    virtual void vf1() = 0;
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

private:
    char m_4[964];
    int m_impl;
    CBrowserQueuePtr m_queue;
    CHBTimer m_timer;
    CBrowserWindowManagerPtr m_windows;
    CHBString m_homeUrl;
    CBrowserJobThread *m_dnsThread;
    CBrowserJobThread *m_netReadThread;
    CHBList<int> m_readDescriptors;
    CHBMutex m_readMutex;
    CHBList<CBrowserConnectRequest> m_connectRequests;
    char m_1052[12];
    CHBMutex m_connectMutex;
    CBrowserJobThread *m_netConnectThread;
};

#endif
