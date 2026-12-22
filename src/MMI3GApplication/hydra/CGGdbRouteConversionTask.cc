/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN22CGGdbRawRouteReferenceC1ERKS_=0x08cbbe28 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZTV24CGGdbRouteConversionTask=0x09811b48 _ZN19CGGdbRouteConverterC1Ev=0x08cad2fc _ZN19CGGdbRouteConverterD1Ev=0x08cad344 memcpy=0x08049910 _ZN24CGGdbRouteConversionTaskC1ERK20SGGdbRouteConversionRK22CGGdbRawRouteReferenceRK22CGGdbDatabaseReferenceP20CGGdbRouteController=0x08c9c074 _ZN24CGGdbRouteConversionTaskD1Ev=0x08c9c1c4 _ZN24CGGdbRouteConversionTaskD0Ev=0x08c9c214 */
#include "CGGdbRouteConversionTask.h"

CGGdbRouteConversionTask::CGGdbRouteConversionTask(const SGGdbRouteConversion &conversion,
                                                   const CGGdbRawRouteReference &rawRoute,
                                                   const CGGdbDatabaseReference &gdb, CGGdbRouteController *controller)
    : m_conversion(conversion), m_rawRoute(rawRoute), m_gdb(gdb), m_controller(controller)
{
    CGnTraceNull trace;
}

CGGdbRouteConversionTask *CGGdbRouteConversionTask::create(const SGGdbRouteConversion &conversion,
                                                           const CGGdbRawRouteReference &rawRoute,
                                                           const CGGdbDatabaseReference &gdb,
                                                           CGGdbRouteController *controller)
{
    CGnTraceNull trace;
    return new CGGdbRouteConversionTask(conversion, rawRoute, gdb, controller);
}

CGGdbRouteConversionTask::~CGGdbRouteConversionTask()
{
    CGnTraceNull trace;
}

void CGGdbRouteConversionTask::complete()
{
    CGnTraceNull trace;
    m_controller->completeConvertRoute(m_conversion, m_rawRoute);
    m_rawRoute.release();
    m_conversion.reset();
    m_gdb.release();
}
