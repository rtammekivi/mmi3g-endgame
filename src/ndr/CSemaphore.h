#ifndef NDR_CSEMAPHORE_H
#define NDR_CSEMAPHORE_H

#pragma interface

#include <semaphore.h>

class CSemaphore {
public:
    CSemaphore();
    virtual ~CSemaphore();
    void init() __asm__("FUN_080822e8");
    int wait(int id) __asm__("FUN_08081c94");
    int post() __asm__("FUN_08081eb8");

    sem_t mSem;
};

#endif
