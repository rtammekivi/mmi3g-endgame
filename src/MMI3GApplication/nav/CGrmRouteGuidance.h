#ifndef CGRMROUTEGUIDANCE_H
#define CGRMROUTEGUIDANCE_H

#include "CNavSemaphore.h"

#pragma interface

class CGrmRoutePreparation;

class CGrmRouteGuidance {
public:
    enum { eIdle, eStartRequested, eStopRequested };

    CGrmRouteGuidance(CGrmRoutePreparation *preparation);

    void requestStart(unsigned short routeHandle, unsigned char orderNumber, unsigned short options) __asm__("FUN_082027f0");
    int requestStop() __asm__("FUN_0820286c");

private:
    CNavSemaphore m_semaphore;
    int m_request;
    unsigned short m_timestamp;
    unsigned short m_routeHandle;
    unsigned char m_orderNumber;
    unsigned short m_options;
    CGrmRoutePreparation *m_preparation;
};

class CRoute {
public:
    int checkCurrentPosition(void *way) __asm__("FUN_082026dc");

private:
    int m_startPosition;
    int m_endPosition;
    int m_tolerance;
};

unsigned short nextTimestamp() __asm__("FUN_08201908");

#endif
