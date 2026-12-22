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
    CHeapSingleFileJob();
    virtual ~CHeapSingleFileJob();

    CGdbLoader *m_loader;
    char *m_data;
    unsigned long long m_offset;
    unsigned m_dataSize;
    unsigned m_position;
    int m_232;
};

#endif
