#ifndef CPRIORITYMANAGER_H
#define CPRIORITYMANAGER_H

#include "CGRPMJob.h"

struct SPriorityEntry {
    unsigned short application;
    int value;
};

class CPriorityMap {
public:
    int indexOf(const unsigned short &application) __asm__("FUN_090438e8");
    SPriorityEntry &at(int index) __asm__("FUN_0904387c");
    void remove(int index) __asm__("FUN_090439a4");
    int insert(const unsigned short &application, const int &value) __asm__("FUN_0874ab88");

private:
    int m_0;
};

class CPriorityManager {
public:
    int priorityOf(unsigned short application) __asm__("FUN_090439bc");

private:
    int m_0;
    CPriorityMap m_priorities;
};

#endif
