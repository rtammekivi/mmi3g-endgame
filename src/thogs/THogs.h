#ifndef THOGS_H
#define THOGS_H

#include "THBVector.h"

struct ThreadInfo {
    int pid;
    int tid;
    int clock;
    unsigned long long time;
    float load;
    char threadName[64];
    char processName[64];
};

template <class T> int operator<(const T &a, const T &b)
{
    return b.load < a.load;
}

inline int operator>(const ThreadInfo &a, const ThreadInfo &b)
{
    return b < a;
}

class THogs : public THBVector<ThreadInfo> {
public:
    THogs();
    ~THogs() {}

    void usage();
    int parseOptions(int argc, char **argv);
    void run();

private:
    void sortByLoad()
    {
        THBCompare<ThreadInfo> compare;

        sort(0, m_size - 1, compare);
    }
    void reset() { clear(); }
    void printLoad();
    void readTimes();
    void readThreads();

    int m_cyclic;
    int m_delay;
    int m_refresh;
    int m_threadNames;
    int m_priority;
    float m_loadLimit;
    unsigned long long m_time;
};

#endif
