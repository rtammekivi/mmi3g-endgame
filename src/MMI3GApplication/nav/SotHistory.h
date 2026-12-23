#ifndef SOTHISTORY_H
#define SOTHISTORY_H

#pragma interface
#include "SotPositionQueue.h"

struct SotSharedState {
    enum { Valid = 0x55aa00ff };

    char m_0[8];
    char m_positions[5384];
    SotTracerState m_tracer;
    SNavPosition m_position;
    char m_53832[774100];
    int m_magic;
};

typedef void (*TSotPrint)(const char *text, void *stream);

class SotHistory : public SotMessageBase {
public:
    SotHistory();
    virtual ~SotHistory();
    virtual int start(SotNavigation *navigation);
    void update() __asm__("FUN_08f37684");
    int sendChange() __asm__("FUN_08f37598");
    int handleCommand(int id, const char *command, char *output, int size) __asm__("FUN_08f3774c");

private:
    SotWayPointTracer m_tracer;
    SNavPosition m_position;
};

#endif
