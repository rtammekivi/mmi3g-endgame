/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_self=0x0804c3f0 pthread_setname_np=0x080495c8 pthread_exit=0x080492d4 abort=0x0804a294 ClockId=0x0804ca2c */
#include "CHBThread.h"

extern "C" {
int pthread_self();
int pthread_setname_np(int thread, const char *name);
void pthread_exit(void *status);
void abort() __attribute__((noreturn));
int ClockId(int process, int thread);
}
unsigned long long hbClockGet(int id) __asm__("FUN_08080730");
void hbLogError(int channel, int level, int error, const char *text) __asm__("FUN_0807fb38");
extern const char messageSetName[] __asm__("s_093d5f28");
extern const char messageResetName[] __asm__("s_093d5f40");

void hbSetThreadName(const char *name)
{
    int error = pthread_setname_np(pthread_self(), name);
    if (error != 0)
        hbLogError(0, 4, error, name ? messageSetName : messageResetName);
}

void hbExitThread()
{
    hbSetThreadName(0);
    pthread_exit(0);
    abort();
}

unsigned long long CHBThread::cpuTime()
{
    unsigned long long time = 0;
    int id = ClockId(0, m_tid);
    if (id != -1)
        time = hbClockGet(id);
    return time;
}
