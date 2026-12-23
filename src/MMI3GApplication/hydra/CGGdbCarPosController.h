#ifndef CGGDBCARPOSCONTROLLER_H
#define CGGDBCARPOSCONTROLLER_H

#pragma interface

#include "CGHydraInterface.h"
#include "CGnTrace.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapReference.h"

extern "C" void *memset(void *to, int value, unsigned size);

class CGGdbController;

struct SGCarMovement {
    int m_heading;
    int m_4[4];
    unsigned char m_isAbsolute;
};

class CGPositionGdbReference : public CHeapReference {
};

struct SGCarPositionConversion {
    SGPoint m_position;
    short m_direction;
    SGRouteKey m_routeKey;
    int m_32;
    SGCarMovement m_movement;
    int m_60;
    CGPositionGdbReference m_gdb;
    int m_defaultLayerIndex;
    int m_routeLayerIndex;
    int m_76;
    int m_80;
    int m_token;
};

class CGGdbCarPosController {
public:
    CGGdbCarPosController(CGGdbController *gdbController);
    ~CGGdbCarPosController();
    void handleNewRawPos(const SGCarPositionConversion &conversion) __asm__("FUN_08c9633c");
    void sendCarPosition(const SGMatchedPosition &position) __asm__("FUN_08c96328");
    void repeatLastRouteConversion() __asm__("FUN_08c968f0");
    void handleCompleteConversion(const SGMatchedPosition &position) __asm__("FUN_08c969b8");

    CGGdbController *m_gdbController;
    CGTaskQueue *m_taskQueue;
    int m_isTaskRunning;
    int m_12;
    SGCarPositionConversion m_current;
    int m_hasNext;
    SGCarPositionConversion m_next;
    int m_hasLast;
    SGCarPositionConversion m_last;
    SGMatchedPosition m_position;
};

class CGGdbPositionMatchingTask : public CGTask {
public:
    CGGdbPositionMatchingTask(CGGdbCarPosController *controller, const SGCarPositionConversion &conversion);
    virtual ~CGGdbPositionMatchingTask();
    virtual bool execute() __asm__("FUN_08c95ed8");
    virtual void complete() __asm__("FUN_08c96070");
    static CGGdbPositionMatchingTask *create(CGGdbCarPosController *controller,
                                             const SGCarPositionConversion &conversion) __asm__("FUN_08c96184");

    CGGdbCarPosController *m_controller;
    SGCarPositionConversion m_conversion;
    SGMatchedPosition m_position;
};

#endif
