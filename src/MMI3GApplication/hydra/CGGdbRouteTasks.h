#ifndef CGGDBROUTETASKS_H
#define CGGDBROUTETASKS_H

#pragma interface

#include "CGGdbRouteController.h"

class CGGdbRouteSingleContainerTask : public CGTask {
public:
    CGGdbRouteSingleContainerTask(CGGdbRouteController *controller, int token, int client, unsigned layer,
                                  unsigned long long container, const CGGdbDatabaseReference &gdb,
                                  CHeapObject *administrator, CGGdbRouteTileBuilder *tileBuilder,
                                  const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key, CHeapManagement *heap);
    virtual ~CGGdbRouteSingleContainerTask();
    virtual bool execute() __asm__("FUN_08c96efc");
    virtual void complete() __asm__("FUN_08c97420");
    static CGGdbRouteSingleContainerTask *create(CGGdbRouteController *controller, int token, int client,
                                                 unsigned layer, unsigned long long container,
                                                 const CGGdbDatabaseReference &gdb, CHeapObject *administrator,
                                                 CGGdbRouteTileBuilder *tileBuilder,
                                                 const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key,
                                                 CHeapManagement *heap) __asm__("FUN_08c96e88");

    CGGdbRouteController *m_controller;
    int m_token;
    int m_client;
    unsigned m_layer;
    unsigned long long m_position;
    CGGdbDatabaseReference m_gdb;
    CHeapObject *m_administrator;
    CGGdbRouteTileBuilder *m_tileBuilder;
    CGGdbRawRouteReference m_rawRoute;
    SGRouteKey m_key;
    CHeapManagement *m_heap;
    int m_result;
    SGSingleContainer m_container;
};

class CGGdbRouteContainersInAreaTask : public CGTask {
public:
    CGGdbRouteContainersInAreaTask(CGGdbRouteController *controller, int token, int client,
                                   const CHBList<SGPoint> &area, unsigned layer, CGGdbDatabase *gdb, int level,
                                   const CGGdbRawRouteReference &rawRoute);
    virtual ~CGGdbRouteContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c976a8");
    virtual void complete() __asm__("FUN_08c974b8");
    static CGGdbRouteContainersInAreaTask *create(CGGdbRouteController *controller, int token, int client,
                                                  const CHBList<SGPoint> &area, unsigned layer, CGGdbDatabase *gdb,
                                                  int level, const CGGdbRawRouteReference &rawRoute)
        __asm__("FUN_08c97648");

    CGGdbRouteController *m_controller;
    int m_token;
    int m_client;
    CHBList<SGPoint> m_area;
    unsigned m_layer;
    CGGdbDatabase *m_gdb;
    int m_level;
    CGGdbRawRouteReference m_rawRoute;
    int m_result;
    CHBList<SGContainerElement> m_containers;
};

#endif
