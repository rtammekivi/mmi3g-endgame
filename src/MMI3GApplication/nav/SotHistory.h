#ifndef SOTHISTORY_H
#define SOTHISTORY_H

#include "SotWayPointTracer.h"

struct SotSharedState {
    enum { Valid = 0x55aa00ff };

    char m_0[5392];
    SotTracerState m_tracer;
    SNavPosition m_position;
    char m_53832[774100];
    int m_magic;
};

class SotPositionQueue {
public:
    int read(const SNavPosition *last, SNavPosition *position) __asm__("FUN_08f3ae64");
};

class SotNavigation {
public:
    SotPositionQueue *positions() __asm__("FUN_08f3e00c");
};

typedef void (*TSotPrint)(const char *text, void *stream);

class SotHistory {
public:
    int restore() __asm__("FUN_08f37450");
    void update() __asm__("FUN_08f37684");
    int sendChange() __asm__("FUN_08f37598");
    int handleCommand(int id, const char *command, void *output, void *stream) __asm__("FUN_08f3774c");

private:
    int m_0;
    SotNavigation *m_navigation;
    SotWayPointTracer m_tracer;
    SNavPosition m_position;
};

#endif
