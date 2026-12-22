#ifndef CASWDLPROCESSTIMEREVENT_H
#define CASWDLPROCESSTIMEREVENT_H

#pragma interface

#include "CHBString.h"

class CSWTimer;

class CASWDLTimerListener {
public:
    CASWDLTimerListener();
    virtual ~CASWDLTimerListener();
    virtual void onTimer(const CSWTimer *timer) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSWTimer {
public:
    CSWTimer(CASWDLTimerListener *listener, const CHBString &name);
    virtual ~CSWTimer();
    virtual void v2();
    virtual void stop();
    virtual void v4();
    virtual bool matches(const CSWTimer *timer) const;
    CHBString name() const __asm__("FUN_086ed188");
};

class CSWTimerMap {
public:
    ~CSWTimerMap();
    int count() const { return m_count; }
    CSWTimer *&at(int index) __asm__("FUN_086a16dc");
    int find(const int &id) const __asm__("FUN_086a21a8");
    void insert(const int &id, CSWTimer *const &timer) __asm__("FUN_086a2548");

private:
    int m_count;
    int m_4[6];
};

class CSWTimerIdMap {
public:
    struct Entry {
        CHBString m_name;
        int m_id;
    };

    ~CSWTimerIdMap();
    int count() const { return m_count; }
    const Entry &entry(int index) const __asm__("FUN_0861e174");
    int &at(int index) __asm__("FUN_0861e1ac");
    int find(const CHBString &name) const __asm__("FUN_0861eab8");
    void insert(const CHBString &name, const int &id) __asm__("FUN_08620b88");
    void removeAt(int index) __asm__("FUN_086a2c88");
    void removeAll() __asm__("FUN_086a35f0");

private:
    int m_count;
    int m_4[6];
};

class CASWDLTimerHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void onStartTimer();
    virtual void onDeviceTimer(int device);
    virtual void onBlockTimer(int device);
    virtual void onRequestTimer(int device);
    virtual void onEraseTimer(int device);
    virtual void onResetTimer(int device);
    virtual void onCheckTimer(int device);
    virtual void onMediaTimer();
    virtual void onVersionTimer(int device);
    virtual void onReleaseTimer();
    virtual void onRetryTimer(int device);
    virtual void onShutdownTimer();
    virtual void onProgressTimer(int device);
};

class CASWDLEventProcessor {
public:
    CASWDLEventProcessor();
    virtual ~CASWDLEventProcessor();
};

class CASWDLProcessTimerEvent : public CASWDLEventProcessor, public CASWDLTimerListener {
public:
    virtual ~CASWDLProcessTimerEvent();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void stopProcessing(int id) __asm__("FUN_086a31b8");
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void onTimer(const CSWTimer *timer) __asm__("FUN_086a1e78");
    void removeIds(int id) __asm__("FUN_086a362c");

private:
    void deleteTimers(CSWTimerMap &timers) __asm__("FUN_086a16f4");
    void createTimer(CSWTimer *&timer, const CHBString &name) __asm__("FUN_086a110c");
    CSWTimer *createTimerOnDemand(const CHBString &name, int id, CSWTimerMap &timers) __asm__("FUN_086a2620");
    int deviceId(const CHBString &name, int id) __asm__("FUN_086a1da0");
    void setId(const CHBString &name, int id) __asm__("FUN_086a25ac");
    void removeName(const CHBString &name, int expected) __asm__("FUN_086a2ca0");
    void stopTimer(CSWTimer *timer, const CHBString &name, int expected) __asm__("FUN_086a2d4c");
    void stopTimers(const CHBString &name, int id, CSWTimerMap &timers, int expected) __asm__("FUN_086a2e00");
    bool isDeviceTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1c2c");
    bool isBlockTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1c4c");
    bool isRequestTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1cb4");
    bool isEraseTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1c70");
    bool isResetTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1bec");
    bool isCheckTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1c0c");
    bool isVersionTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1ba4");
    bool isRetryTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1bc8");
    bool isProgressTimer(const CSWTimer *timer, int &id) __asm__("FUN_086a1c90");

    CASWDLTimerHandler *m_handler;
    CSWTimerMap m_deviceTimers;
    CSWTimerMap m_blockTimers;
    CSWTimerMap m_resetTimers;
    CSWTimerMap m_checkTimers;
    CSWTimer *m_mediaTimer;
    CSWTimer *m_shutdownTimer;
    CSWTimerMap m_requestTimers;
    CSWTimerMap m_eraseTimers;
    CSWTimer *m_startTimer;
    CSWTimerMap m_versionTimers;
    CSWTimerMap m_retryTimers;
    CSWTimer *m_releaseTimer;
    CSWTimerMap m_progressTimers;
    CSWTimerIdMap m_ids;
    CHBString m_deviceName;
    CHBString m_startName;
    CHBString m_blockName;
    CHBString m_requestName;
    CHBString m_eraseName;
    CHBString m_resetName;
    CHBString m_checkName;
    CHBString m_versionName;
    CHBString m_retryName;
    CHBString m_progressName;
    CHBString m_mediaName;
    CHBString m_releaseName;
    CHBString m_shutdownName;
};

#endif
