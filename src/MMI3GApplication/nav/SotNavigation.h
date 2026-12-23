#ifndef SOTNAVIGATION_H
#define SOTNAVIGATION_H

#pragma interface
#include "CCISSotGpsMost.h"
#include "SotHistory.h"
#include "SotMatchMessage.h"

class SotTraceStream {
public:
    SotTraceStream(STraceChannel *channel, char *buffer, unsigned int size);

private:
    int m_0[3];
};

class SotTask {
public:
    SotTask();
    virtual ~SotTask();

private:
    int m_4[3];
};

class SotReadiness {
public:
    SotReadiness();
    void start() __asm__("FUN_08f42dfc");
    void restart() __asm__("FUN_08f42e84");
    int isReady() __asm__("FUN_08f42e54");
    void update() __asm__("FUN_08f42ed4");

private:
    int m_0;
};

class AcdTrip : public SotMessageBase {
public:
    AcdTrip();
    virtual ~AcdTrip();

private:
    int m_8[154];
};

class SotNavigation : public SotTask {
public:
    SotNavigation();
    virtual ~SotNavigation();
    SotPositionQueue *positions() __asm__("FUN_08f3e00c");
    void start() __asm__("FUN_08f3df7c");
    void configureTraces() __asm__("FUN_08f3dee0");
    void waitForPower() __asm__("FUN_08f3e020");
    void run() __asm__("FUN_08f3e120");
    const char *handleCommand(const char *command) __asm__("FUN_08f3e1fc");

private:
    SotInput m_input;
    SotPositionQueue m_positions;
    CCISSotGpsMost m_gps;
    SotHistory m_history;
    AcdTrip m_acd;
    SotMessageBase *m_modules[10];
    int m_moduleCount;
    SotReadiness m_readiness;
    int m_isStarted;
    SotTraceStream m_debugStream;
    SotTraceStream m_warningStream;
    SotTraceStream m_errorStream;
};

#endif
