#ifndef CGMEDIADETECTORDEVCTRL_H
#define CGMEDIADETECTORDEVCTRL_H
#pragma interface

#include "CGMediaDetectorWorker.h"

struct CMediaState {
    CMediaState();
    ~CMediaState();

    CHBString m_rule;
    CHBString m_mountPath;
    CHBString m_device;
};

class CMediaStateList {
public:
    CMediaStateList();
    ~CMediaStateList();
    void append(const CMediaState &state) __asm__("FUN_083d1120");

private:
    int m_0[3];
    int m_default[3];
};

class CMountpointList {
public:
    CMountpointList();
    ~CMountpointList();
    int count() const { return m_count; }
    CMediaDetectorMountpoint &operator[](int index) __asm__("FUN_083d0c00");
    int indexOf(const CMediaDetectorMountpoint &mountpoint) const __asm__("FUN_083d0c38");
    void append(const CMediaDetectorMountpoint &mountpoint) __asm__("FUN_083d1534");
    void remove(int first, int last) __asm__("FUN_083d0e44");

private:
    int m_count;
    int m_4[7];
};

class CHBTimerHandler {
public:
    CHBTimerHandler();
    virtual ~CHBTimerHandler();
    virtual void onTimer();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerHandler *handler);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int interval, int isSingleShot) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

struct CMediaDetectorEvent {
    int m_0[5];
    CMediaDetectorMountpoint m_mountpoint;
};

class CMediaDetectorEventReceiver {
public:
    CMediaDetectorEventReceiver();
    virtual ~CMediaDetectorEventReceiver();
    virtual void onEvent(const CMediaDetectorEvent &event);

private:
    int m_4[3];
};

void subscribeMediaDetectorEvents(CMediaDetectorEventReceiver *receiver) __asm__("FUN_083d06f4");

class CHBDevCtrl {
public:
    CHBDevCtrl();
    virtual ~CHBDevCtrl();

private:
    int m_4[4];
};

class CSGMediaDetectorStub {
public:
    CSGMediaDetectorStub();
    virtual ~CSGMediaDetectorStub();
    virtual void vf2();
    virtual void vf3();
    virtual void setMountpoints(const CMountpointList &mountpoints) __asm__("FUN_084683a8");
    virtual void setMediaStates(const CMediaStateList &states) __asm__("FUN_08468404");
    virtual void informationMedia(const CHBString &rule, const CHBString &mountPath, const CHBString &device);
    virtual void vf7();
    virtual void vf8();

private:
    int m_4[42];
};

class CHBThread {
public:
    void run(CHBWorkerThread *worker) __asm__("FUN_08083618");
};

class CMediaDetectorThreadArgument {
public:
    CMediaDetectorThreadArgument(const CMediaDetectorConfig *config) : m_config(config) {}
    void run(CHBThread *thread) __asm__("FUN_083d0ebc");

private:
    const CMediaDetectorConfig *m_config;
};

enum { NO_THREAD = 0x7fff };

class CGMediaDetectorDevCtrl : public CHBDevCtrl,
                               public CSGMediaDetectorStub,
                               public CMediaDetectorEventReceiver,
                               public CHBTimerHandler {
public:
    CGMediaDetectorDevCtrl(const CMediaDetectorConfig &config);
    virtual ~CGMediaDetectorDevCtrl();
    virtual void onEvent(const CMediaDetectorEvent &event) __asm__("FUN_083d15e4");
    virtual void onTimer() __asm__("FUN_083d0cf8");

private:
    void startWorker() __asm__("FUN_083d0cb0");
    void stopWorker() __asm__("FUN_083d0808");
    void onMatched(const CMediaDetectorMountpoint &mountpoint) __asm__("FUN_083d1550");
    void onUnmatched(const CMediaDetectorMountpoint &mountpoint) __asm__("FUN_083d11fc");
    void updateMediaStates(CMountpointList &mountpoints) __asm__("FUN_083d113c");
    void notifyMedia(const CMediaDetectorMountpoint &mountpoint) __asm__("FUN_083d0778");

    unsigned short m_thread;
    CMediaDetectorConfig m_config;
    CHBTimer m_restartTimer;
    CMountpointList m_mountpoints;
};

#endif
