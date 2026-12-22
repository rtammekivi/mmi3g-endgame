#ifndef CHBCPULOAD_H
#define CHBCPULOAD_H

#pragma interface

#include "CHBString.h"
#include "CHBThreadInfoVector.h"

struct CHBThreadLoad {
    int m_processId;
    int m_threadId;
    int m_clock;
    unsigned long long m_time;
    int m_20;
    float m_load;
};

class CHBThreadLoadList {
public:
    CHBThreadLoadList();
    int count() const { return m_count; }
    CHBThreadLoad &at(int index) const __asm__("FUN_0808160c");
    void clear() __asm__("FUN_0808184c");
    void reserve(int count) __asm__("FUN_080813fc");
    void append(const CHBThreadLoad &load) __asm__("FUN_080819a0");

private:
    int m_count;
    int m_4;
    CHBThreadLoad *m_data;
    CHBThreadLoad m_default;
};

struct CHBThreadLoadResult {
    CHBThreadLoadResult();
    ~CHBThreadLoadResult();

    int m_processId;
    int m_threadId;
    float m_load;
    CHBString m_processName;
    CHBString m_threadName;
    CHBString m_priority;
};

class CHBThreadLoadResultList {
public:
    int count() const { return m_count; }
    CHBThreadLoadResult &at(int index) __asm__("FUN_0806a9b4");
    void clear() __asm__("FUN_0808453c");
    void reserve(int count) __asm__("FUN_080843ec");
    void append(const CHBThreadLoadResult &result) __asm__("FUN_080846e4");

private:
    int m_count;
};

class CHBCpuLoad {
public:
    typedef CHBThreadInfoVector (*ThreadSource)();

    CHBCpuLoad(ThreadSource source, unsigned short capacity, unsigned short delay);
    void measureTotal(float *load, int restart) __asm__("FUN_080811c4");
    void restartTotal() __asm__("FUN_08081184");
    void start() __asm__("FUN_080819bc");
    void finish(CHBThreadLoadResultList &results, int count) __asm__("FUN_08081644");

private:
    void addProcessData(CHBThreadLoadResultList &results) __asm__("FUN_08081470");
    void addThreadNames(CHBThreadLoadResultList &results) __asm__("FUN_0808430c");
    const char *findThreadName(int processId, int threadId) __asm__("FUN_08084220");
    void collect(CHBThreadLoadResultList &results, int count) __asm__("FUN_08084700");
    int threadId(int id) const __asm__("FUN_080812dc");

    CHBThreadLoadList m_loads;
    CHBThreadInfoVector m_threads;
    ThreadSource m_source;
    unsigned long long m_startTime;
    unsigned long long m_totalStartTime;
    unsigned long long m_idleStartTime;
    int m_idleClock;
    unsigned short m_capacity;
    unsigned short m_delay;
};

#endif
