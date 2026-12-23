/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-builtin -fcheck-new */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sched.h>
#include <time.h>
#include <sys/neutrino.h>
#include "SignalHandler.h"
#include "THogs.h"

extern "C" {
#include "proc_utils.h"
int __getset_thread_name(pid_t pid, int tid, const char *name, int len, char *old, int size);
}

void THogs::usage()
{
    printf("\nUsage:\n");
    printf("   thogs v1.0 - display and update information about top cpu threads\n\n");
    printf("   by SPOT group\n\n");
    printf("   thogs [-c] [-d (delay)] [-l (loadLimit)] [-r (refreshTime)] [-t]\n");
    printf("   Options:\n");
    printf("      -c             - cyclic mode\n");
    printf("      -d delay       - delay(msec) for update output (default: 3000)\n");
    printf("      -l loadLimit   - min load of a thread to be printed (default: 0.1)\n");
    printf("      -p prio        - priority for running thogs\n");
    printf("      -r n           - update of the process and thread list after n cycles (default: 10)\n");
    printf("      -t             - print threadnames\n");
}

int THogs::parseOptions(int argc, char **argv)
{
    int error = 0;
    int c;

    while ((c = getopt(argc, argv, "cd:l:p:r:t")) != -1) {
        switch (c) {
        case 'c':
            m_cyclic = 1;
            break;
        case 'd':
            m_delay = strtol(optarg, NULL, 0);
            if (m_delay <= 0)
                error = 1;
            break;
        case 'l':
            sscanf(optarg, "%f", &m_loadLimit);
            if (m_loadLimit < 0)
                error = 1;
            break;
        case 'p':
            m_priority = strtol(optarg, NULL, 0);
            if (m_priority < 1 || m_priority > 63) {
                error = 1;
                m_priority = 10;
            }
            break;
        case 'r':
            m_refresh = strtol(optarg, NULL, 0);
            if (m_refresh <= 0)
                error = 1;
            break;
        case 't':
            m_threadNames++;
            break;
        default:
            error = 1;
            break;
        }
    }
    return error;
}

THogs::THogs()
{
    m_cyclic = 0;
    m_delay = 3000;
    m_refresh = 10;
    m_threadNames = 0;
    m_loadLimit = 0.1;
    m_priority = 10;
}

void THogs::readTimes()
{
    ClockTime(CLOCK_MONOTONIC, NULL, &m_time);
    for (int i = m_size; i-- > 0;) {
        ThreadInfo &thread = (*this)[i];
        unsigned long long time = 0;

        if (ClockTime(thread.clock, NULL, &time) != -1)
            thread.time = time;
    }
}

static inline float limitLoad(float load)
{
    if (load > 100)
        load = 0;
    __asm__("" : : : "fr0");
    return load;
}

void THogs::printLoad()
{
    if (m_size > 0) {
        unsigned long long now = 0;
        struct timespec ts;

        clock_gettime(CLOCK_MONOTONIC, &ts);
        int ms = (ts.tv_sec * 1000000000ULL + ts.tv_nsec) / 1000000;
        printf("\nthogs %d:%02d:%02d,%03d:\n", ms / 3600000, ms / 60000 % 60, ms / 1000 % 60, ms % 1000);
        ClockTime(CLOCK_MONOTONIC, NULL, &now);
        unsigned long long elapsed = now - m_time;
        int i;
        for (i = 0; i < m_size; i++) {
            ThreadInfo &thread = (*this)[i];
            unsigned long long time = thread.time;

            if (ClockTime(thread.clock, NULL, &time) != -1) {
                float load = (float)(time - thread.time) * 100.0 / (float)elapsed;
                thread.load = limitLoad(load);
            } else {
                thread.load = 0;
            }
            thread.time = time;
        }
        m_time = now;
        sortByLoad();
        for (i = 0; i < m_size; i++) {
            ThreadInfo &thread = (*this)[i];

            if (thread.load >= m_loadLimit) {
                const char *processName = "";
                const char *threadName = "";
                const char *separator = "";

                switch (m_threadNames) {
                case 0:
                    processName = "";
                    break;
                case 2:
                    processName = thread.processName;
                    separator = " - ";
                    threadName = thread.threadName;
                    break;
                case 1:
                    threadName = thread.threadName;
                    break;
                }
                if (strcmp(thread.threadName, "no name") == 0) {
                    threadName = "";
                    separator = "";
                }
                printf("%6.2f %7d %3d %s%s%s\n", thread.load, thread.pid, thread.tid, processName, separator,
                       threadName);
            }
        }
    }
}

void THogs::readThreads()
{
    DIR *dir = opendir("/proc");

    if (dir != NULL) {
        struct dirent *entry;

        reset();
        for (;;) {
            entry = readdir(dir);
            if (entry == NULL)
                break;
            int pid = atoi(entry->d_name);

            if (pid > 0) {
                int last = 0;
                int tid = 1;
                char *name = get_name_for_pid(pid, 0);

                get_num_threads(pid, &last);
                if (last < 1 || last > 500) {
                    printf("thogs: maxThreadID out of range (1-499) for pid %d top tid %d\n", pid, last);
                } else {
                    for (; tid <= last; tid++) {
                        register int clock __asm__("r12") = ClockId(pid, tid);

                        if (clock != -1) {
                            ThreadInfo thread;

                            if (m_threadNames != 0) {
                                memset(thread.threadName, 0, sizeof(thread.threadName));
                                __getset_thread_name(pid, tid, NULL, -1, thread.threadName,
                                                     sizeof(thread.threadName) - 1);
                            }
                            if (name != NULL)
                                memcpy(thread.processName, name, sizeof(thread.processName) - 1);
                            else
                                memset(thread.processName, 0, sizeof(thread.processName));
                            thread.pid = pid;
                            thread.tid = tid;
                            thread.clock = clock;
                            thread.load = 0;
                            append(thread);
                        }
                    }
                }
            }
        }
    }
    closedir(dir);
}

void THogs::run()
{
    int cycle = 0;

    setprio(getpid(), m_priority);
    readThreads();
    readTimes();
    do {
        cycle++;
        delay(m_delay);
        printLoad();
        if (cycle % m_refresh == 0) {
            readThreads();
            readTimes();
        }
    } while (m_cyclic);
}

int main(int argc, char **argv)
{
    SignalHandler *signals = new SignalHandler;
    THogs *hogs = new THogs;

    if (hogs->parseOptions(argc, argv)) {
        hogs->usage();
        exit(1);
    }
    hogs->run();
    delete signals;
    return 0;
}
