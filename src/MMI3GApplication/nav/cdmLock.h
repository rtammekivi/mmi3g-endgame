#ifndef CDMLOCK_H
#define CDMLOCK_H

struct SCdmLock {
    int m_values[4];
};

int lockCdm(SCdmLock *lock, const char *user) __asm__("FUN_08e9a4c4");
void unlockCdm(SCdmLock *lock, const char *user) __asm__("FUN_08e9a55c");

#endif
