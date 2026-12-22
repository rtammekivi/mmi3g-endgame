#ifndef CMUTEX_H
#define CMUTEX_H

#pragma interface

int getThreadId() __asm__("FUN_080b55c8");

struct CGnNativeMutex {
    int m_count;
    unsigned m_owner;
};

class CMutex {
public:
    CMutex(const char *name);
    virtual ~CMutex();
    void lock() __asm__("FUN_080b675c");
    void unlock() __asm__("FUN_080b68b8");
    bool isOwner() const { return m_threadId == getThreadId(); }

    const char *m_name;
    int m_threadId;
    int m_lockCounter;
    CGnNativeMutex m_mutex;
    const char *m_copyOfName;
    int m_index;
};

#endif
