#ifndef CHDDMGRINTIMPL_H
#define CHDDMGRINTIMPL_H

#pragma interface

struct CHBTraceInfo;

void *operator new(unsigned size) throw();
void operator delete(void *p);

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor, int patch);

    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_patch;
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int isCyclic) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct SHddRequestEvent;

struct SHddConnectionEvent {
    int state() const { return stateOf(&m_payload); }

private:
    static int stateOf(const int *payload) __asm__("FUN_08533884");

    int m_0[5];
    int m_payload;
};

struct SHddStateEvent;
struct SHddDataEvent;
struct SHddTemperature;
struct SHddVibration;
struct SHddShutdown;
struct SHddError;

#define HDD_EVENT(name, payload)                                                                                       \
    struct name {                                                                                                      \
        const payload &value() const { return *(const payload *)m_payload; }                                           \
                                                                                                                       \
    private:                                                                                                           \
        int m_event[5];                                                                                                \
        int m_payload[1];                                                                                              \
    }

HDD_EVENT(SHddTemperatureEvent, SHddTemperature);
HDD_EVENT(SHddVibrationEvent, SHddVibration);
HDD_EVENT(SHddShutdownEvent, SHddShutdown);
HDD_EVENT(SHddErrorEvent, SHddError);

#undef HDD_EVENT

#define HDD_RECEIVER(name, event, attachLabel, detachLabel)                                                            \
    class name {                                                                                                       \
    public:                                                                                                            \
        name();                                                                                                        \
        virtual ~name();                                                                                               \
        virtual void processEvent(const event &e) = 0;                                                                 \
        void attach() __asm__(attachLabel);                                                                            \
        void detach() __asm__(detachLabel);                                                                            \
                                                                                                                       \
    private:                                                                                                           \
        int m_4[3];                                                                                                    \
    }

HDD_RECEIVER(CHddRequestReceiver, SHddRequestEvent, "FUN_0852e560", "FUN_0852e640");
HDD_RECEIVER(CHddStateReceiver, SHddStateEvent, "FUN_0852e544", "FUN_0852e624");
HDD_RECEIVER(CHddConnectionReceiver, SHddConnectionEvent, "FUN_0852e5ec", "FUN_0852e6cc");
HDD_RECEIVER(CHddDataReceiver, SHddDataEvent, "FUN_0852e5d0", "FUN_0852e6b0");
HDD_RECEIVER(CHddTemperatureReceiver, SHddTemperatureEvent, "FUN_0852e57c", "FUN_0852e65c");
HDD_RECEIVER(CHddVibrationReceiver, SHddVibrationEvent, "FUN_0852e5b4", "FUN_0852e694");
HDD_RECEIVER(CHddShutdownReceiver, SHddShutdownEvent, "FUN_0852e598", "FUN_0852e678");
HDD_RECEIVER(CHddErrorReceiver, SHddErrorEvent, "FUN_0852e608", "FUN_0852e6e8");

#undef HDD_RECEIVER

struct CHBJobId {
    CHBJobId() : m_thread(0), m_id(0) {}
    CHBJobId(const CHBJobId &id) : m_thread(id.m_thread), m_id(id.m_id) {}

    CHBJobId &operator=(const CHBJobId &id)
    {
        m_thread = id.m_thread;
        m_id = id.m_id;
        return *this;
    }

    int m_thread;
    int m_id;
};

class CHddReadJob {
public:
    CHddReadJob(int updateStatic, int updateIdentity);

private:
    int m_0[17];
};

class CHBThread {
public:
    CHBThread(const char *name, int priority);
    ~CHBThread();
    CHBJobId add(CHddReadJob *job) __asm__("FUN_08305dac");
    int isCompleted(const CHBJobId &id) __asm__("FUN_08c77a40");
    void stop() __asm__("FUN_08c779f8");

private:
    int m_0[10];
};

class CHddMutex {
public:
    CHddMutex();
    ~CHddMutex();
    void stop() __asm__("FUN_08533aac");

private:
    int m_0;
};

class CHddStatistics {
public:
    CHddStatistics();
    ~CHddStatistics();

private:
    int m_0[40];
};

class CHddMgrIntStub {
public:
    CHddMgrIntStub();
    ~CHddMgrIntStub();
    void setMounted(int isMounted) __asm__("FUN_0853bcdc");
    void invalidate(unsigned attribute) __asm__("FUN_0853a9c4");
    void connectionLost() __asm__("FUN_0852e4f0");
    void connectionEstablished() __asm__("FUN_08530a04");
    void temperatureChanged(const SHddTemperature &temperature) __asm__("FUN_08531290");
    void vibrationChanged(const SHddVibration &vibration) __asm__("FUN_08531354");
    void shutdownRequested(const SHddShutdown &shutdown) __asm__("FUN_0853130c");
    void errorOccurred(const SHddError &error) __asm__("FUN_085313a4");

    int settingsState() const { return m_settingsState; }
    int identityState() const { return m_identityState; }
    int isStaticRead() const { return m_isStaticRead; }

private:
    int m_0[106];
    int m_settingsState;
    int m_428[31];
    int m_identityState;
    int m_556[10];

public:
    int m_isStaticRead;
};

class CHddStateMachine {
public:
    CHddStateMachine();
    ~CHddStateMachine();

private:
    int m_0[33];
};

class CHddMgrIntClient {
public:
    CHddMgrIntClient(CHddMgrIntStub *stub, const int &timeout);
    ~CHddMgrIntClient();

private:
    int m_0[8];
};

class CHddMgrIntImpl : public CHBObject,
                       public CHBTimerListener,
                       public CHddRequestReceiver,
                       public CHddStateReceiver,
                       public CHddConnectionReceiver,
                       public CHddDataReceiver,
                       public CHddTemperatureReceiver,
                       public CHddVibrationReceiver,
                       public CHddShutdownReceiver,
                       public CHddErrorReceiver {
public:
    CHddMgrIntImpl();
    virtual ~CHddMgrIntImpl();
    virtual void processEvent(const CHBTimerEvent &event) __asm__("FUN_0852ead4");
    virtual void processEvent(const SHddStateEvent &event) __asm__("FUN_0852eb8c");
    virtual void processEvent(const SHddConnectionEvent &event) __asm__("FUN_0852ec10");
    virtual void processEvent(const SHddRequestEvent &event) __asm__("FUN_0852ed1c");
    virtual void processEvent(const SHddDataEvent &event) __asm__("FUN_0852edc4");
    virtual void processEvent(const SHddTemperatureEvent &event) __asm__("FUN_0852ee08");
    virtual void processEvent(const SHddShutdownEvent &event) __asm__("FUN_0852ee30");
    virtual void processEvent(const SHddVibrationEvent &event) __asm__("FUN_0852ee5c");
    virtual void processEvent(const SHddErrorEvent &event) __asm__("FUN_0852ee84");

    void traceVersion() __asm__("FUN_0852e720");
    void readData(int isForced) __asm__("FUN_0852e94c");

private:
    CHddMutex m_mutex;
    CHBThread m_dataReader;
    CHBTimer *m_timer;
    CHddStatistics m_statistics;
    CHddMgrIntStub m_stub;
    CHddStateMachine m_stateMachine;
    CHddMgrIntClient m_client;
};

#endif
