/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: TimerTimeout=0x0804d0bc MsgReceivePulse=0x0804b5f0 atomic_clr=0x0804a630 sleep=0x08049d1c ionotify=0x0804b954 __get_errno_ptr=0x0804acc0 strerror=0x080491bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "HBNal.h"
#include "HBNalSys.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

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
    ETIMEDOUT = 260,
    _NTO_TIMEOUT_RECEIVE = 0x20,
    _NOTIFY_ACTION_POLLARM = 3
};

struct sigevent {
    int sigev_notify;
    int sigev_coid;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct _pulse {
    unsigned short type;
    unsigned short subtype;
    signed char code;
    unsigned char zero[3];
    int value;
    int scoid;
};

struct CGNalEvent {
    int m_isPending;
    int m_file;
    int m_flags;
    sigevent m_event;
};

extern "C" {
int *__get_errno_ptr() __attribute__((const));
char *strerror(int error);
unsigned sleep(unsigned seconds);
void atomic_clr(volatile unsigned *value, unsigned bits);
int ionotify(int file, int action, int flags, const sigevent *event);
int TimerTimeout(int clock, int flags, const sigevent *notify, const unsigned long long *time, unsigned long long *old);
int MsgReceivePulse(int channel, void *pulse, int size, void *info);
}

int nalSysControlDevice() __asm__("FUN_09372748");
void nalSysStart() __asm__("FUN_09372e78");
int nalSysLldControlReceived() __asm__("FUN_0937294c");
int nalSysLldDataReceived() __asm__("FUN_09372a44");
void nalServiceStart() __asm__("FUN_093b7f9c");
void nalTimerExpired() __asm__("FUN_093b7f30");
void nalMhpTxDelayExpired() __asm__("FUN_093b7d20");

extern CGNalMutex mutex __asm__("d_09d8c490");
extern volatile unsigned pendingFlags __asm__("d_09d8c628");
extern CGNalEvent events[EVENT_COUNT] __asm__("d_09d8c580");
extern int channel __asm__("d_09d8c634");
extern sigevent timeoutEvent __asm__("d_09d8c638");
extern const CHBTraceInfo traceService __asm__("d_09d8c55c");
extern const char textIonotifyError[] __asm__("s_09a18a2c");
extern const char textReceiveError[] __asm__("s_09a18a64");

int netServiceRun()
{
    CHBTrace trace(&traceService);
    int isIdle = 1;
    atomic_clr(&pendingFlags, 0xffffffff);
    mutex.lock();
    nalSysStart();
    nalServiceStart();
    nalSysAttachI2cInterrupt(&events[EVENT_I2C].m_event);
    if (events[EVENT_CONTROL].m_file == -1)
        events[EVENT_CONTROL].m_file = nalSysControlDevice();
    mutex.unlock();
    for (int i = 0; i < EVENT_COUNT; i++) {
        if (events[i].m_file == -1 || events[i].m_isPending)
            continue;
        int status = ionotify(events[i].m_file, _NOTIFY_ACTION_POLLARM, events[i].m_flags, &events[i].m_event);
        if (status == -1) {
            trace.error(textIonotifyError, strerror(errno), i);
            sleep(1);
        } else if (status == 0) {
            events[i].m_isPending = 1;
        } else {
            switch (i) {
            case EVENT_CONTROL:
                isIdle = 0;
                mutex.lock();
                nalSysLldControlReceived();
                mutex.unlock();
                break;
            case EVENT_DATA:
                mutex.lock();
                nalSysLldDataReceived();
                mutex.unlock();
            default:
                isIdle = 0;
            }
        }
    }
    if (isIdle == 1) {
        unsigned long long timeout = 2000000000;
        _pulse pulse;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, &timeoutEvent, &timeout, 0);
        if (MsgReceivePulse(channel, &pulse, sizeof(pulse), 0) != -1) {
            switch (pulse.value) {
            case EVENT_NAL_TIMER:
                mutex.lock();
                nalTimerExpired();
                mutex.unlock();
                break;
            case EVENT_I2C:
                mutex.lock();
                nalSysLldI2cReceived();
                mutex.unlock();
                break;
            case EVENT_CONTROL:
                mutex.lock();
                nalSysLldControlReceived();
                mutex.unlock();
                break;
            case EVENT_DATA:
                mutex.lock();
                nalSysLldDataReceived();
                mutex.unlock();
                break;
            case EVENT_MHP_TX_DELAY:
                mutex.lock();
                nalMhpTxDelayExpired();
                mutex.unlock();
                break;
            }
            events[pulse.value].m_isPending = 0;
        } else if (errno != ETIMEDOUT) {
            trace.error(textReceiveError, strerror(errno));
        }
    }
    return 0;
}
