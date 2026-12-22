#ifndef CHEAPLOADJOBPOOLBASE_H
#define CHEAPLOADJOBPOOLBASE_H

#include "CHeapJobBase.h"
#include "CMutex.h"

#pragma interface

class CHeapJobCreator {
public:
    virtual CHeapJobBase *createJob() = 0;
};

class CHeapLoadJobPoolBase {
public:
    enum { MaximumJobAmount = 9999 };

    CHeapLoadJobPoolBase(int initialSize, int growSize, CHeapJobCreator *creator);
    virtual ~CHeapLoadJobPoolBase();

    int reallocate(int newSize) __asm__("FUN_08cc4b38");
    CHeapJobBase *allocateJob() __asm__("FUN_08cc4c90");

    CMutex m_mutex;
    CHeapJobCreator *m_creator;
    CHeapJobBase **m_jobs;
    short m_jobAmount;
    short m_growSize;
    short m_currentJob;
};

#endif
