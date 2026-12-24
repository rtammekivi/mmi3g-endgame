#ifndef CRBDIAGQUEUE_H
#define CRBDIAGQUEUE_H

#pragma interface

#include "CDiagParameters.h"

class CRBDiagExecInfo;
class CRBDiagRunner;
class CRBDiagTarget;

class CRBDiagTargetBlock {
public:
    int process(class CRBDiagQueuedInput *input, CRBDiagRunner *factory) __asm__("FUN_093a6788");
    virtual ~CRBDiagTargetBlock();
};

class CRBDiagTarget {
public:
    CRBDiagTarget(CRBDiagTargetBlock *block, unsigned short function, int channel);
    virtual ~CRBDiagTarget();

private:
    CRBDiagTargetBlock *m_block;
    unsigned short m_function;
    int m_channel;
};

class CRBDiagQueuedInput : public CRBDiagTarget {
public:
    CRBDiagQueuedInput(CRBDiagExecInfo *execInfo, const CRBDiagTarget &target, CDiagParameters *values);
    CRBDiagQueuedInput(const CRBDiagQueuedInput &other);
    virtual ~CRBDiagQueuedInput();

    CRBDiagTargetBlock *block() const __asm__("FUN_093a55a4");
    CRBDiagExecInfo *execInfo() const __asm__("FUN_093a55b4");
    CDiagParameters *values() const __asm__("FUN_093a55c4");
    CRBDiagQueuedInput *next() const __asm__("FUN_093a55e4");
    void setNext(CRBDiagQueuedInput *next) __asm__("FUN_093a55d4");

private:
    CRBDiagExecInfo *m_execInfo;
    CDiagParameters *m_values;
    CRBDiagQueuedInput *m_next;
};

class CRBDiagInputQueue {
public:
    CRBDiagInputQueue();
    ~CRBDiagInputQueue();
    int count() const { return m_count; }
    void append(CRBDiagQueuedInput *input) __asm__("FUN_093a5940");
    CRBDiagQueuedInput *removeFirst() __asm__("FUN_093a567c");

private:
    int m_count;
    CRBDiagQueuedInput *m_first;
    CRBDiagQueuedInput *m_last;
};

class CRBDiagBlockList {
public:
    CRBDiagBlockList();
    ~CRBDiagBlockList();
    int count() const { return m_count; }
    CRBDiagTargetBlock *&at(int index) __asm__("FUN_093a5ab0");

private:
    int m_count;
    int m_capacity;
    CRBDiagTargetBlock **m_blocks;
    CRBDiagTargetBlock *m_default;
};

class CRBDiagMutex {
public:
    CRBDiagMutex();
    ~CRBDiagMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CRBDiagRunnerBase {
public:
    virtual ~CRBDiagRunnerBase();
    virtual void send(const CRBDiagQueuedInput *input, CDiagParameters *values) = 0;
    virtual int run() = 0;
};

class CRBDiagRunner : public CRBDiagRunnerBase {
public:
    virtual ~CRBDiagRunner();
    virtual void send(const CRBDiagQueuedInput *input, CDiagParameters *values);
    virtual int run();

private:
    CRBDiagBlockList m_blocks;
    CRBDiagInputQueue m_queue;
    CRBDiagMutex m_mutex;
};

#endif
