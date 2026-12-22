#ifndef CGDBLOADER_H
#define CGDBLOADER_H

#include "CHeapJobQueue.h"

#pragma interface

class CHeapJobBase;

class CGdbLoader {
public:
    virtual int startJob(CHeapJobBase *job) = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual int isAvailable(unsigned long long offset, int size) = 0;
    virtual void release() = 0;
};

CHeapJobBase *createLoadJob(CGdbLoader *loader, unsigned long long offset, int size, void *data) __asm__("FUN_08cc4630");
int readFromSingleFile(CGdbLoader *loader, CHeapJobQueue *queue, unsigned long long offset, int size, char *data)
    __asm__("FUN_08cc468c");

#endif
