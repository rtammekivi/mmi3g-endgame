#ifndef CGNSYSTEM_H
#define CGNSYSTEM_H

struct CGnClock {
    unsigned long long m_cyclesPerSecond;
    volatile unsigned long long m_timeAdjustment;
    volatile unsigned long long m_nanoseconds;
};

void yieldThread() __asm__("FUN_080b5404");
void delayThread(int seconds) __asm__("FUN_080b5410");
unsigned compareExchange(volatile unsigned *destination, unsigned expected, unsigned value) __asm__("FUN_080b5420");
void lockSpin(volatile unsigned *lock) __asm__("FUN_080b570c");
void unlockSpin(volatile unsigned *lock) __asm__("FUN_080b5744");
void openClock() __asm__("FUN_080b5434");
void closeClock() __asm__("FUN_080b5480");
unsigned getMilliseconds() __asm__("FUN_080b54bc");
double getSeconds() __asm__("FUN_080b54ec");
int getThreadId() __asm__("FUN_080b55c8");
int getThreadClock() __asm__("FUN_080b55dc");
int getProcessId() __asm__("FUN_080b5604");
void suspendProcess(int status) __asm__("FUN_080b56ec");
int formatText(char *buffer, int size, const char *format, __builtin_va_list arguments) __asm__("FUN_080b5610");
int formatText(char *buffer, int size, const char *format, ...) __asm__("FUN_080b565c");

struct CGnTimeText {
    const char *set(double seconds) __asm__("FUN_080b5750");

    char m_text[20];
};

#endif
