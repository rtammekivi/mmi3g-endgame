/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c timer_timeout=0x0804b900 mount=0x0804bc48 umount=0x0804c070 __get_errno_ptr=0x0804acc0 strerror=0x080491bc __udivdi3_i4=0x0804c428 */
#include "CHBTrace.h"

struct timespec {
    int tv_sec;
    long tv_nsec;
};

struct sigevent {
    int sigev_notify;
    int sigev_4[3];
};

enum { SIGEV_UNBLOCK = 5, EINTR = 4 };

extern "C" {
int timer_timeout(int, int, const sigevent *, const timespec *, timespec *);
int mount(const char *, const char *, int, const char *, const void *, int);
int umount(const char *, int);
int *__get_errno_ptr(void);
char *strerror(int);
}
#define errno (*__get_errno_ptr())

unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");
unsigned long long hbElapsed(unsigned long long start) __asm__("FUN_08096730");
void postMountResult(int *result) __asm__("FUN_08824774");

extern const CHBTraceInfo traceMountJob __asm__("d_09cfca04");
extern const char *mountDevice __asm__("d_09a3baa4");
extern const char *mountPoint __asm__("d_09a3baa0");
extern const char mountType[] __asm__("d_09658d2c");
extern const char msgExecuted[] __asm__("s_09658cb0");
extern const char msgTimeoutFailed[] __asm__("s_09658cdc");
extern const char msgMountTime[] __asm__("s_09658d30");
extern const char msgMountTimeout[] __asm__("s_09658d58");
extern const char msgMountInterrupted[] __asm__("s_09658d80");
extern const char msgMountDone[] __asm__("s_09658dbc");
extern const char msgMountNotOk[] __asm__("s_09658dc8");
extern const char msgUmountTime[] __asm__("s_09658df4");
extern const char msgUmountTimeout[] __asm__("s_09658e1c");
extern const char msgUmountInterrupted[] __asm__("s_09658e44");
extern const char msgUmountDone[] __asm__("s_09658e80");
extern const char msgUmountNotOk[] __asm__("s_09658e8c");
extern const char msgFailed[] __asm__("s_09658eb8");

class CBrowserMountJob {
public:
    bool execute() __asm__("FUN_08824794");

private:
    int m_0[9];
    int m_command;
    int m_timeout;
    int m_count;
};

bool CBrowserMountJob::execute()
{
    CHBTrace trace(&traceMountJob);
    int status = 0;
    int command = m_command;
    int result;
    timespec timeout;
    timeout.tv_sec = m_timeout / 1000;
    timeout.tv_nsec = m_timeout % 1000 * 1000000;
    sigevent event;
    event.sigev_notify = SIGEV_UNBLOCK;
    m_count++;
    if (trace.isEnabled(64))
        trace.debug(msgExecuted, command, m_count);
    switch (command) {
    case 1: {
        unsigned long long start = hbClockTime(0);
        if (timer_timeout(2, 80, &event, &timeout, 0) == -1)
            trace.warning(msgTimeoutFailed, m_timeout, strerror(errno));
        status = mount(mountDevice, mountPoint, 1, mountType, 0, 0);
        trace.info(msgMountTime, int((hbElapsed(start) + 1) / 1000000));
        if (status == -1) {
            if (errno == EINTR)
                trace.error(msgMountTimeout);
            else
                trace.error(msgMountInterrupted);
            result = 0;
        } else if (((status >> 8) & 255) == 0) {
            trace.info(msgMountDone);
            result = command;
        } else {
            trace.warning(msgMountNotOk);
            result = 0;
        }
        break;
    }
    case 2: {
        unsigned long long start = hbClockTime(0);
        if (timer_timeout(2, 80, &event, &timeout, 0) == -1)
            trace.warning(msgTimeoutFailed, m_timeout, strerror(errno));
        status = umount(mountPoint, 0x4000);
        trace.info(msgUmountTime, int((hbElapsed(start) + 1) / 1000000));
        if (status == -1) {
            if (errno == EINTR)
                trace.error(msgUmountTimeout);
            else
                trace.error(msgUmountInterrupted);
            result = 0;
        } else if (((status >> 8) & 255) == 0) {
            trace.info(msgUmountDone);
            result = 1;
        } else {
            trace.warning(msgUmountNotOk);
            result = 0;
        }
        break;
    }
    }
    if (m_count <= 3) {
        if (!result) {
            trace.warning(msgFailed, command, m_count);
            return false;
        }
    }
    postMountResult(&result);
    return true;
}
