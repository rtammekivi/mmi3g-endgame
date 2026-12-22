#ifndef CGLITTASKS_H
#define CGLITTASKS_H

#pragma interface

#include "CGLitController.h"

enum { MaximumLitContainerAmount = 100 };

class CGLitPoiGetContainerTask : public CGTask {
public:
    CGLitPoiGetContainerTask(CGLitController *controller, int token, int client, int multiple, unsigned layer,
                             const unsigned long long *containers, unsigned short containerAmount,
                             const CISLitDirectoryReference &litDirectory, const CISLitTilesReference &litTiles,
                             unsigned short layerIndex, void *heapBase);
    virtual ~CGLitPoiGetContainerTask();
    virtual bool execute() __asm__("FUN_08c9f2dc");
    virtual void complete() __asm__("FUN_08c9ef00");
    static CGLitPoiGetContainerTask *create(CGLitController *controller, int token, int client, unsigned layer,
                                            unsigned long long container,
                                            const CISLitDirectoryReference &litDirectory,
                                            const CISLitTilesReference &litTiles, unsigned short layerIndex,
                                            void *heapBase) __asm__("FUN_08c9f154");
    static CGLitPoiGetContainerTask *create(CGLitController *controller, int token, int client, unsigned layer,
                                            CHBList<unsigned long long> containers,
                                            const CISLitDirectoryReference &litDirectory,
                                            const CISLitTilesReference &litTiles, unsigned short layerIndex,
                                            void *heapBase) __asm__("FUN_08c9f24c");

    CGLitController *m_controller;
    int m_token;
    int m_client;
    int m_multiple;
    unsigned m_layer;
    unsigned long long m_handles[MaximumLitContainerAmount];
    unsigned short m_handleAmount;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    unsigned short m_layerIndex;
    void *m_heapBase;
    int m_result;
    SGSingleContainer m_container;
    CHBList<SGSingleContainer> m_containers;
};

class CGLitPoiContainersInAreaTask : public CGTask {
public:
    CGLitPoiContainersInAreaTask(CGLitController *controller, int token, int client, const CHBList<SGPoint> &area,
                                 unsigned layer, const CISLitDirectoryReference &litDirectory,
                                 const CISLitTilesReference &litTiles, unsigned short layerIndex);
    virtual ~CGLitPoiContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c9f8cc");
    virtual void complete() __asm__("FUN_08c9f61c");
    static CGLitPoiContainersInAreaTask *create(CGLitController *controller, int token, int client,
                                                const CHBList<SGPoint> &area, unsigned layer,
                                                const CISLitDirectoryReference &litDirectory,
                                                const CISLitTilesReference &litTiles, unsigned short layerIndex)
        __asm__("FUN_08c9f7e8");

    CGLitController *m_controller;
    int m_token;
    int m_client;
    CHBList<SGPoint> m_area;
    unsigned m_layer;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    unsigned short m_layerIndex;
    int m_result;
    CHBList<SGContainerElement> m_containers;
};

#endif
