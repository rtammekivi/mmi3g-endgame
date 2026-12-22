#ifndef CHBJOBQUEUE_H
#define CHBJOBQUEUE_H

#pragma interface

#include "CHBJob.h"

typedef CHBJobId CJobId;

extern const CJobId invalidJobId __asm__("d_09d0ad54");

class CHBJobQueue {
public:
    CHBJobQueue(const char *name, int priority);
    ~CHBJobQueue();
    void stop() __asm__("FUN_08c779f8");
    CJobId add(CHBJob *job) __asm__("FUN_08305dac");
    int isFinished(const CJobId &id) __asm__("FUN_08c77a40");
    int cancel(const CJobId &id) __asm__("FUN_08c77aac");

private:
    char m_0[40];
};

#endif
