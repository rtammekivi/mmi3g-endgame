#ifndef HBSINGLEPROCESS_H
#define HBSINGLEPROCESS_H

struct CHBThreadEntry {
    const char *m_name;
    void *m_create;
    int m_count;
};

struct CHBProcessConfig {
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
