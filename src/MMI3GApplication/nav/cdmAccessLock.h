#ifndef CDMACCESSLOCK_H
#define CDMACCESSLOCK_H

struct SCdmAccessLock {
    int m_values[4];
};

void initCdmAccessLock(SCdmAccessLock *lock) __asm__("FUN_08e9a8ec");
int acquireCdmAccessLock(SCdmAccessLock *lock, const char *user) __asm__("FUN_08e9a904");
void releaseCdmAccessLock(SCdmAccessLock *lock, const char *user) __asm__("FUN_08e9a980");

#endif
