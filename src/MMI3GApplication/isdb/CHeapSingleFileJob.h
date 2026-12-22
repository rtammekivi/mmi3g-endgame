#ifndef CHEAPSINGLEFILEJOB_H
#define CHEAPSINGLEFILEJOB_H

#include "CGdbLoader.h"
#include "CHeapJobBase.h"

#pragma interface

class CHeapJob : public CHeapJobBase {
public:
    CHeapJob();
    virtual ~CHeapJob();

    int m_204;
};

class CHeapSingleFileJob : public CHeapJob {
public:
    enum { ErrorNone = 0, ErrorRead = 5 };

    CHeapSingleFileJob();
    virtual ~CHeapSingleFileJob();
    virtual void start() __asm__("FUN_08cc43bc");
    virtual void invalidateDataBuffer() __asm__("FUN_08cc4484");
    virtual void handleData(const void *data, unsigned long long offset, unsigned size) __asm__("FUN_08cc4494");

    void initialise(unsigned short jobId, CGdbLoader *loader, int isFree) __asm__("FUN_08cc4260");
    void fail(int error) __asm__("FUN_08cc42e4");

    CGdbLoader *m_loader;
    char *m_data;
    unsigned long long m_offset;
    unsigned m_dataSize;
    unsigned m_position;
    int m_232;
};

#endif
