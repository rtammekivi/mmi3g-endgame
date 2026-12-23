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
    CHBThreadLoad &at(int index) const __asm__("FUN_08057e44");
    void clear() __asm__("FUN_08058084");
    void reserve(int count) __asm__("FUN_08057c34");
    void append(const CHBThreadLoad &load) __asm__("FUN_080581d8");

private:
    int m_count;
    int m_4;
    CHBThreadLoad *m_data;
    CHBThreadLoad m_default;
};

struct CHBThreadLoadResult {
    CHBThreadLoadResult();
    ~CHBThreadLoadResult();
    CHBThreadLoadResult &operator=(const CHBThreadLoadResult &other) __asm__("FUN_0805a7f4");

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
    CHBThreadLoadResult &at(int index) __asm__("FUN_08045ff0");
    void clear() __asm__("FUN_0805ab68");
    void reserve(int count) __asm__("FUN_0805aa18");
    void append(const CHBThreadLoadResult &result) __asm__("FUN_0805ad10");

private:
    int m_count;
};

class CHBCpuLoad {
public:
    typedef CHBThreadInfoVector (*ThreadSource)();

    CHBCpuLoad(ThreadSource source, unsigned short capacity, unsigned short delay);
    void measureTotal(float *load, int restart) __asm__("FUN_080579fc");
    void restartTotal() __asm__("FUN_080579bc");
    void start() __asm__("FUN_080581f4");
    void finish(CHBThreadLoadResultList &results, int count) __asm__("FUN_08057e7c");

private:
    void addProcessData(CHBThreadLoadResultList &results) __asm__("FUN_08057ca8");
    void addThreadNames(CHBThreadLoadResultList &results) __asm__("FUN_0805a938");
    const char *findThreadName(int processId, int threadId) __asm__("FUN_0805a84c");
    void collect(CHBThreadLoadResultList &results, int count) __asm__("FUN_0805ad2c");
    int threadId(int id) const __asm__("FUN_08057b14");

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
