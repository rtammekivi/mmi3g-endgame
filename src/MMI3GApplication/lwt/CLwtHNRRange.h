#ifndef CLWTHNRRANGE_H
#define CLWTHNRRANGE_H

#pragma interface

#include "CLwtJobBase.h"

class CLwtHNRRange : public CLwtJobBase {
public:
    enum { PageSize = 10, NumberSize = 16 };

    CLwtHNRRange();
    virtual ~CLwtHNRRange();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f163e0");

    void addRange(const char *text) __asm__("FUN_08f1633c");

private:
    int m_lowest;
    int m_highest;
};

#endif
