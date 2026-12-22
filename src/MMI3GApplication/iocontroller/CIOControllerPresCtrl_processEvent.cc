/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOControllerPresCtrl.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d01938");
extern const char textEvent[] __asm__("s_096a5c64");
extern const char textData[] __asm__("s_096a5ca8");

void CIOControllerPresCtrl::processEvent(const CIOControllerEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    const unsigned char &domain = event->m_message.m_domain;
    const unsigned char &opType = event->m_message.m_opType;
    const unsigned char &id = event->m_message.m_id;
    trace.info(textEvent, domain, opType, id);
    const CIoctrlMessage &message = event->m_message;
    CPersistenceData data;
    for (signed char i = 4; i < 8; i++) {
        data.append(message.m_data.at(i));
        trace.info(textData, message.m_data.at(i));
    }
    responseIoctrl(message.m_domain, message.m_opType, message.m_id, 0, data);
}
