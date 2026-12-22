#ifndef CHEAPSINGLEFILEJOBPOOL_H
#define CHEAPSINGLEFILEJOBPOOL_H

#include "CHeapLoadJobPoolBase.h"
#include "CHeapSingleFileJob.h"

#pragma interface

class CHeapSingleFileJobPool : public CHeapLoadJobPoolBase, public CHeapJobCreator {
public:
    CHeapSingleFileJobPool(int initialSize, int growSize);
    virtual ~CHeapSingleFileJobPool();
    virtual CHeapJobBase *createJob() __asm__("FUN_08cc483c");

    CHeapSingleFileJobPool *getPool() __asm__("FUN_08cc45b8");
    CHeapSingleFileJob *getJob(CGdbLoader *loader) __asm__("FUN_08cc4604");
};

#endif
