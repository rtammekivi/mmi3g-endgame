#ifndef CMEMCALCROUTEPOINTER_H
#define CMEMCALCROUTEPOINTER_H

#pragma interface

class CGrmPrepareMemCalcRoute;

struct SMemCalcRouteReference {
    CGrmPrepareMemCalcRoute *m_calculation;
};

class CMemCalcRoutePointer {
public:
    CMemCalcRoutePointer(CGrmPrepareMemCalcRoute *calculation = 0);
    CMemCalcRoutePointer(CMemCalcRoutePointer &other);
    CMemCalcRoutePointer(SMemCalcRouteReference reference);
    ~CMemCalcRoutePointer();

    CMemCalcRoutePointer &operator=(CMemCalcRoutePointer &other) __asm__("FUN_081ffe70");
    CMemCalcRoutePointer &operator=(SMemCalcRouteReference reference) __asm__("FUN_081fd6d4");
    operator SMemCalcRouteReference() __asm__("FUN_081ffeac");

    void reset(CGrmPrepareMemCalcRoute *calculation) __asm__("FUN_081fd4cc");
    int isEmpty() const __asm__("FUN_081fd5c8");
    CGrmPrepareMemCalcRoute *get() const __asm__("FUN_081fd5dc");

private:
    CGrmPrepareMemCalcRoute *m_calculation;
};

class CMemCalcRouteFactory {
public:
    CMemCalcRoutePointer create(int isGuided, int isCorridor, int isReorder) __asm__("FUN_0820b2a8");

private:
    int m_0;
    void *m_pool;
};

#endif
