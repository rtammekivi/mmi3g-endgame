#ifndef CHBDOUBLEBARRIER_H
#define CHBDOUBLEBARRIER_H

#pragma interface

class CHBSemaphore {
public:
    int wait(int timeout) __asm__("FUN_080804bc");
    void post() __asm__("FUN_08080678");

private:
    int m_0[8];
};

class CHBDoubleBarrier {
public:
    void wait() __asm__("FUN_08c7b598");
    void releaseAll() __asm__("FUN_08c7b62c");

private:
    struct Gate {
        CHBSemaphore semaphore;
        unsigned total;
        unsigned missing;
    };

    void swap() { m_active = 1 - m_active; }

    Gate m_gates[2];
    char m_active;
};

#endif
