/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: ChannelCreate=0x0804ba18 ConnectAttach=0x0804b4a0 __get_errno_ptr=0x0804acc0 strerror=0x080491bc timer_create=0x08049408 timer_settime=0x0804d0d8 _ZN12CGNalMessageC1Ev=0x0808cd14 _ZN12CGNalMessageD1Ev=0x0808cdc0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "HBNal.h"
#include "HBNalSys.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

#define SIGEV_PULSE_INIT(event, connection, priority, code, value) \
    ((event)->sigev_notify = SIGEV_PULSE, (event)->sigev_coid = (connection), (event)->sigev_priority = (priority), \
     (event)->sigev_code = (code), (event)->sigev_value = (value))

enum {
    NAL_SUCCESS = 0,
    NAL_BUSY = 2,
    NAL_ERROR = 3
};

enum {
    EVENT_NAL_TIMER = 1,
    EVENT_I2C,
    EVENT_CONTROL,
    EVENT_DATA,
    EVENT_MHP_TX_DELAY,
    EVENT_COUNT
};

enum {
    CLOCK_REALTIME = 0,
    CLOCK_MONOTONIC = 2,
    SIGEV_PULSE = 4,
    SIGEV_UNBLOCK = 5,
    _NTO_CHF_FIXED_PRIORITY = 1,
    _NTO_SIDE_CHANNEL = 0x40000000,
    _NOTIFY_COND_INPUT = 0x10000000
};

struct sigevent {
    int sigev_notify;
    int sigev_coid;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct timespec {
    unsigned long tv_sec;
    long tv_nsec;
};

struct itimerspec {
    timespec it_value;
    timespec it_interval;
};

struct CGNalEvent {
    int m_isPending;
    int m_file;
    int m_flags;
    sigevent m_event;
};

extern "C" {
int *__get_errno_ptr() __attribute__((const));
int ChannelCreate(unsigned flags);
int ConnectAttach(int node, int process, int channel, unsigned index, int flags);
int timer_create(int clock, const sigevent *event, int *timer);
int timer_settime(int timer, int flags, const itimerspec *value, itimerspec *old);
char *strerror(int error);
void *memcpy(void *to, const void *from, unsigned size);
}

int nalSysControlDevice() __asm__("FUN_09372748");
int nalSysDataDevice() __asm__("FUN_09372760");
void nalInstallCallbacks() __asm__("FUN_0937326c");
void nalStart() __asm__("FUN_093b7a10");
short hbThreadPriority(int thread) __asm__("FUN_0808380c");

extern void *nalListener __asm__("d_09d8c4a4");
extern const CGNalCallbacks *nalCallbacks __asm__("d_09a5f9b8");
extern const int netServicesError __asm__("d_09a27768");
extern CGNalNetServices netServices __asm__("d_09d8c664");
extern CGNalMutex mutex __asm__("d_09d8c490");
extern volatile unsigned pendingFlags __asm__("d_09d8c628");
extern int isStarted __asm__("d_09d8c4a0");
extern int state49c __asm__("d_09d8c49c");
extern int isNetworkOn __asm__("d_09d8c474");
extern int state498 __asm__("d_09d8c498");
extern CGNalEvent events[EVENT_COUNT] __asm__("d_09d8c580");
extern int mhpTxDelayTimer __asm__("d_09d8c62c");
extern int nalTimer __asm__("d_09d8c630");
extern int channel __asm__("d_09d8c634");
extern sigevent timeoutEvent __asm__("d_09d8c638");
extern int connection __asm__("d_09d8c648");
extern const CHBTraceInfo traceInit __asm__("d_09d8c574");
extern const CHBTraceInfo traceStartTimer __asm__("d_09d8c538");
extern const CHBTraceInfo traceStartMhpTxDelayTimer __asm__("d_09d8c52c");
extern const CHBTraceInfo traceSetExclusiveTransmissionMode __asm__("d_09d8c4b4");
extern const char textMhpTimerError[] __asm__("s_09a189b8");
extern const char textNalTimerError[] __asm__("s_09a189f4");
extern const char textStartTimerError[] __asm__("s_09a18ef0");
extern const char textStartMhpTimerError[] __asm__("s_09a18f24");
extern const char textExclusiveOnFailed[] __asm__("s_09a1904c");
extern const char textExclusiveOn[] __asm__("s_09a190c4");
extern const char textExclusiveOffFailed[] __asm__("s_09a19120");
extern const char textExclusiveOff[] __asm__("s_09a19198");
extern const char textExclusiveUnknown[] __asm__("s_09a191f4");

int netServiceInit(void *listener, const CGNalCallbacks *callbacks, int flags, CGNalMostConfig *config)
{
    CHBTrace trace(&traceInit);
    int result = NAL_SUCCESS;
    nalListener = listener;
    nalCallbacks = callbacks;
    pendingFlags = 0;
    isStarted = 0;
    state49c = 0;
    isNetworkOn = 0;
    state498 = 0;
    if (!callbacks) {
        result = NAL_ERROR;
    } else {
        mutex.lock();
        result = nalSysInit(config);
        mutex.unlock();
        if (result == NAL_SUCCESS) {
            channel = ChannelCreate(_NTO_CHF_FIXED_PRIORITY);
            connection = ConnectAttach(0, 0, channel, _NTO_SIDE_CHANNEL, 0);
            for (int i = 0; i < EVENT_COUNT; i++) {
                events[i].m_file = -1;
                events[i].m_flags = -1;
                events[i].m_isPending = 0;
                SIGEV_PULSE_INIT(&events[i].m_event, connection, hbThreadPriority(0xffff), 0, i);
            }
            timeoutEvent.sigev_notify = SIGEV_UNBLOCK;
            events[EVENT_CONTROL].m_file = nalSysControlDevice();
            events[EVENT_CONTROL].m_flags = _NOTIFY_COND_INPUT;
            events[EVENT_DATA].m_file = nalSysDataDevice();
            events[EVENT_DATA].m_flags = _NOTIFY_COND_INPUT;
            if (timer_create(CLOCK_MONOTONIC, &events[EVENT_MHP_TX_DELAY].m_event, &mhpTxDelayTimer) == -1) {
                result = NAL_ERROR;
                trace.error(textMhpTimerError, strerror(errno));
            }
            if (timer_create(CLOCK_REALTIME, &events[EVENT_NAL_TIMER].m_event, &nalTimer) == -1) {
                result = NAL_ERROR;
                trace.error(textNalTimerError, strerror(errno));
            } else {
                mutex.lock();
                nalInstallCallbacks();
                nalStart();
                mutex.unlock();
            }
        }
    }
    return result;
}

int netServiceSetInstance(unsigned short deviceId, unsigned char instance)
{
    CGNalMessage message;
    unsigned char value = instance;
    message.setDeviceId(deviceId);
    message.m_fblock = 1;
    message.m_instance = 0;
    message.setFunctionId(6);
    message.m_operation = 12;
    message.setLength(1);
    CGNalStream &data = message.m_data;
    data.write(&value, 1);
    return netServiceSendMessage(message);
}

int netServiceChangeFBlock(unsigned short deviceId, unsigned char fblock, unsigned char instance, unsigned char newInstance)
{
    int result = NAL_SUCCESS;
    if (deviceId == 0) {
        if (netServicesError == netServices.deleteAll())
            result = NAL_BUSY;
    } else {
        CGNalMessage message;
        message.setDeviceId(deviceId);
        message.m_fblock = 1;
        message.m_instance = 0;
        message.setFunctionId(0);
        message.m_operation = 2;
        message.setLength(3);
        message.m_data.reserve(3);
        message.m_data << fblock;
        message.m_data << instance;
        message.m_data << newInstance;
        result = netServiceSendMessage(message);
    }
    return result;
}

void netServiceStartTimer(unsigned delay, unsigned period)
{
    CHBTrace trace(&traceStartTimer);
    itimerspec timer;
    timespec value;
    timespec interval;
    value.tv_sec = delay / 1000;
    value.tv_nsec = (delay - value.tv_sec * 1000ULL) * 1000000;
    interval.tv_sec = period / 1000;
    interval.tv_nsec = (period - interval.tv_sec * 1000ULL) * 1000000;
    timer.it_interval = interval;
    timer.it_value = value;
    if (timer_settime(nalTimer, 0, &timer, 0) == -1)
        trace.error(textStartTimerError, strerror(errno));
}

void netServiceStartMhpTxDelayTimer(unsigned delay)
{
    CHBTrace trace(&traceStartMhpTxDelayTimer);
    itimerspec timer;
    timespec value;
    timespec interval;
    value.tv_sec = delay / 1000;
    value.tv_nsec = (delay - value.tv_sec * 1000ULL) * 1000000;
    interval.tv_sec = 0;
    interval.tv_nsec = 0;
    timer.it_interval = interval;
    timer.it_value = value;
    if (timer_settime(mhpTxDelayTimer, 0, &timer, 0) == -1)
        trace.error(textStartMhpTimerError, strerror(errno));
}

int netServiceSetExclusiveMode(int isExclusive)
{
    CHBTrace trace(&traceSetExclusiveTransmissionMode);
    int result = NAL_SUCCESS;
    switch (isExclusive) {
    case 1:
        if (netServicesError == netServices.setExclusiveMode(1)) {
            trace.warning(textExclusiveOnFailed);
            result = NAL_BUSY;
        } else {
            trace.info(textExclusiveOn);
        }
        break;
    case 0:
        if (netServicesError == netServices.setExclusiveMode(0)) {
            trace.warning(textExclusiveOffFailed);
            result = NAL_BUSY;
        } else {
            trace.info(textExclusiveOff);
        }
        break;
    default:
        trace.warning(textExclusiveUnknown);
        break;
    }
    return result;
}
