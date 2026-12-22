#ifndef CNAVSEMAPHORE_H
#define CNAVSEMAPHORE_H

class CNavSemaphore {
public:
    CNavSemaphore();
    ~CNavSemaphore();

    int acquire() __asm__("FUN_081fd0fc");
    bool release() __asm__("FUN_081fd138");

    bool enter() { return acquire() == 1; }
    void leave() { bool released = release(); }
    int enterFailed()
    {
        int failed = acquire();
        failed ^= 1;
        return failed;
    }

private:
    char m_semaphore[16];
    int m_timeout;
};

#endif
