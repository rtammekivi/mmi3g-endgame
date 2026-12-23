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

int operator<(const ThreadInfo &a, const ThreadInfo &b);

class THogs : public THBVector<ThreadInfo> {
public:
    THogs();

    void usage();
    int parseOptions(int argc, char **argv);
    void run();

private:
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
