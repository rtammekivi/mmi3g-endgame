#ifndef CSENSORQUEUE_H
#define CSENSORQUEUE_H

class CSensorQueue {
public:
    enum { MaximumSize = 436 };

    int getFree() const __asm__("FUN_09383010");
    void peek(void *target, int size, int isTaken) __asm__("FUN_093830e0");
    void put(const void *data, int size) __asm__("FUN_09383228");
    int getAmount() const { return m_putAmount - m_takenAmount; }

    short m_isOpen;
    char *m_data;
    int m_size;
    int m_putAmount;
    int m_takenAmount;
    int m_head;
    int m_tail;
};

extern CSensorQueue sensorQueue __asm__("d_09d94c20");

#endif
