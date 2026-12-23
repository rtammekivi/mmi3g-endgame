#ifndef HBSINGLEPROCESS_H
#define HBSINGLEPROCESS_H

struct CHBThreadEntry {
    CHBThreadEntry(const char *name, void *create, int count) : m_name(name), m_create(create), m_count(count) {}

    const char *m_name;
    void *m_create;
    int m_count;
};

struct CHBProcessConfig {
    CHBProcessConfig(const char *mainThread, const char *watchdogThread, const char *a20, const char *traceThread, int threads,
                     int contexts, const CHBThreadEntry *entries, unsigned short process, unsigned short instance,
                     unsigned checksum, int shutdownTime)
        : m_mainThread(mainThread), m_4(0), m_8(0), m_12(0), m_watchdogThread(watchdogThread), m_20(a20),
          m_traceThread(traceThread), m_28(0), m_32(0), m_threads(threads), m_contexts(contexts), m_entries(entries),
          m_process(process), m_instance(instance), m_checksum(checksum), m_shutdownTime(shutdownTime)
    {
    }

    const char *m_mainThread;
    int m_4;
    int m_8;
    int m_12;
    const char *m_watchdogThread;
    const char *m_20;
    const char *m_traceThread;
    int m_28;
    int m_32;
    int m_threads;
    int m_contexts;
    const CHBThreadEntry *m_entries;
    unsigned short m_process;
    unsigned short m_instance;
    unsigned m_checksum;
    int m_shutdownTime;
};

int hbRunProcess(const CHBProcessConfig &config, int count, char **arguments) __asm__("FUN_08044ad8");

#endif
