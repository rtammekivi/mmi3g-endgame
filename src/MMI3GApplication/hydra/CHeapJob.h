#ifndef CHEAPJOB_H
#define CHEAPJOB_H

#pragma interface

#include "CHeapJobBase.h"

class CHeapJob : public CHeapJobBase {
public:
    CHeapJob();
    virtual ~CHeapJob();
    void initialize(int jobId, int isFree) __asm__("FUN_08ca7724");

    int m_204;
};

#endif
