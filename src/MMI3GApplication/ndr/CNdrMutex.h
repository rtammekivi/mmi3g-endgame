#ifndef CNDRMUTEX_H
#define CNDRMUTEX_H

#pragma interface

struct pthread_mutex_t {
    int m_count;
    unsigned m_owner;
};

class CNdrMutex {
public:
    CNdrMutex(const char *name);
    CNdrMutex(int type);
    virtual ~CNdrMutex();

    void init() __asm__("FUN_08f58878");
    void lock(int id) __asm__("FUN_08f56af4");
    void unlock() __asm__("FUN_08f56bfc");

private:
    int waitFor(pthread_mutex_t *mutex, int id, int thread) __asm__("FUN_08f56a20");

    pthread_mutex_t m_mutex;
    int m_owner;
    const char *m_name;
};

#endif
