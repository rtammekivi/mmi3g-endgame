#ifndef CGGDBROUTECONVERSIONTASK_H
#define CGGDBROUTECONVERSIONTASK_H

#pragma interface

#include "CGGdbMostRouteProvider.h"

class CGGdbRouteConverter {
public:
    CGGdbRouteConverter();
    ~CGGdbRouteConverter();

    int m_0[29038];
};

class CGGdbRouteConversionTask : public CGTask {
public:
    CGGdbRouteConversionTask(const SGGdbRouteConversion &conversion, const CGGdbRawRouteReference &rawRoute,
                             const CGGdbDatabaseReference &gdb, CGGdbRouteController *controller);
    virtual ~CGGdbRouteConversionTask();
    virtual bool execute() __asm__("FUN_08c9c26c");
    virtual void complete() __asm__("FUN_08c9c610");
    static CGGdbRouteConversionTask *create(const SGGdbRouteConversion &conversion,
                                            const CGGdbRawRouteReference &rawRoute, const CGGdbDatabaseReference &gdb,
                                            CGGdbRouteController *controller) __asm__("FUN_08c9c170");

    SGGdbRouteConversion m_conversion;
    CGGdbRawRouteReference m_rawRoute;
    CGGdbDatabaseReference m_gdb;
    CGGdbRouteConverter m_converter;
    CGGdbRouteController *m_controller;
};

#endif
