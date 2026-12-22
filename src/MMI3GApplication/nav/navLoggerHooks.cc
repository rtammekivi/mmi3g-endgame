/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#include "navSignPosts.h"

struct SLoggerHooks {
    unsigned int m_enabled;
    int m_4;
    int (*m_isActive)(int channel);
    int m_c;
    int (*m_isDue)(int force);
    void (*m_flush)(int force);
};

extern SLoggerHooks *const s_loggerHooks __asm__("d_09467248");
extern bool s_isLoggerReady __asm__("d_09cc6cfa");
extern unsigned char s_loggerRequest __asm__("d_09cc6cf4");
extern short s_loggerCount __asm__("d_09cc6cf8");
extern char s_loggerEntries[1856] __asm__("d_09cc65b4");

int lockLogger() __asm__("FUN_08e88dc8");
int unlockLogger() __asm__("FUN_08e88de0");

void initLogger(int force) __asm__("FUN_082c0144");
int isLogging(unsigned int kind, int channel) __asm__("FUN_082c01c0");
int flushLogger(int force, unsigned int kind) __asm__("FUN_082c02a8");

void initLogger(int force)
{
    if (force || !s_isLoggerReady) {
        lockLogger();
        if (force || !s_isLoggerReady) {
            memset(&s_loggerRequest, 0, 1);
            memset(&s_loggerCount, 0, 2);
            memset(s_loggerEntries, 0, 1856);
            s_isLoggerReady = true;
        }
        unlockLogger();
    }
}

int isLogging(unsigned int kind, int channel)
{
    int isActive = 1;
    if (s_loggerHooks->m_enabled & kind) {
        if (!s_loggerHooks->m_isActive(channel))
            isActive = 0;
    }
    return isActive;
}

int flushLogger(int force, unsigned int kind)
{
    SLoggerHooks *const &hooks = s_loggerHooks;
    int isFlushed = 0;
    if (hooks->m_enabled & kind) {
        lockLogger();
        int isForced = 0;
        if (force || ((s_loggerRequest >> 1) & 1))
            isForced = 1;
        int isDue = 0;
        if (isForced || s_loggerRequest || hooks->m_isDue(1))
            isDue = 1;
        s_loggerRequest = 0;
        unlockLogger();
        if (isDue) {
            hooks->m_flush(isForced);
            isFlushed = 1;
        }
    }
    return isFlushed;
}
