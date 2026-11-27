#ifndef CVIDEOWATCHDOGWORKER_H
#define CVIDEOWATCHDOGWORKER_H

#pragma interface

#define DEVCTL_VWD_WAIT_FOR_ERROR 0xc0040503

class CVideoManager;

class CIODevice {
public:
    int devctl(int dcmd, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    int lastResult() __asm__("FUN_08082e10");
};

class CHBWorker {
public:
    CHBWorker();
    virtual ~CHBWorker();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int execute() = 0;

private:
    char m_pad4[44 - 4];
};

struct CVideoWatchdogInfo {
    int m_type;
    unsigned m_status;
};

class CVideoWatchdogNotification {
public:
    CVideoWatchdogNotification(const CVideoWatchdogInfo &info) __asm__("FUN_08430550");
    ~CVideoWatchdogNotification() __asm__("FUN_0843057c");

private:
    CVideoWatchdogInfo m_info;
};

class CHBEvent {
public:
    CHBEvent();
    virtual ~CHBEvent();
    virtual int v2();
    virtual void post();

private:
    char m_pad4[20 - 4];
};

template <class T>
class CHBEventData : public CHBEvent {
public:
    CHBEventData(const T &data);
    virtual ~CHBEventData();

private:
    T m_data;
};

class CVideoWatchdogNotificationEvent : public CHBEventData<CVideoWatchdogNotification> {
public:
    CVideoWatchdogNotificationEvent(const CVideoWatchdogNotification &data);
    virtual ~CVideoWatchdogNotificationEvent();
    static void *operator new(unsigned size) throw();
    static CVideoWatchdogNotificationEvent *create(const CVideoWatchdogNotification &data) __asm__("FUN_084307ec");
};

class CVideoWatchdogWorker : public CHBWorker {
public:
    CVideoWatchdogWorker(CVideoManager *manager, CIODevice *device, int timeout);
    virtual ~CVideoWatchdogWorker();
    virtual int execute() __asm__("FUN_08430824");

private:
    CVideoManager *m_manager;
    CIODevice *m_device;
    int m_timeout;
    unsigned long long m_56;
    int m_state;
};

#endif
