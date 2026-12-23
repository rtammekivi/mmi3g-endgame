#ifndef CDMMUTEX_H
#define CDMMUTEX_H

struct SCdmMutex {
    void *m_values[2];
};

int createCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88e3c");
int acquireCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88f4c");
int releaseCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88ed8");

#endif
