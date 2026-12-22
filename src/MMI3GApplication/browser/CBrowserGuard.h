#ifndef CBROWSERGUARD_H
#define CBROWSERGUARD_H

class CBrowserMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

class CBrowserGuard {
public:
    explicit CBrowserGuard(CBrowserMutex *mutex) : m_mutex(mutex) { mutex->lock(); }
    ~CBrowserGuard() { m_mutex->unlock(); }

private:
    CBrowserMutex *m_mutex;
};

#endif
