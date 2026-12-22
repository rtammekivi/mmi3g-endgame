#ifndef CGRMWAYNUMBERPOOL_H
#define CGRMWAYNUMBERPOOL_H

#include "CNavSemaphore.h"

struct SGrmScoutParameter {
    int m_start;
    int m_destination;
    int m_0[14];
};

struct SGrmWayNumber {
    SGrmWayNumber();

    int m_number;
    unsigned short m_id;
    int m_active;
    int m_used;
    SGrmScoutParameter m_scoutParameter;
};

class CGrmWayNumberPool {
public:
    CGrmWayNumberPool();

    int acquire() __asm__("FUN_082015fc");
    void release(int number) __asm__("FUN_082016c0");
    void deactivate(int number) __asm__("FUN_08201720");
    void setId(int number, int id) __asm__("FUN_08201780");
    int getId(int number) __asm__("FUN_082017dc");
    int getScoutParameter(int id, SGrmScoutParameter *parameter) __asm__("FUN_0820186c");

private:
    enum { NumberOfWays = 20 };

    int findNumber(int number) const __asm__("FUN_08201698");
    int findId(int id) const __asm__("FUN_08201840");

    SGrmWayNumber m_ways[NumberOfWays];
    CNavSemaphore m_semaphore;
};

#endif
