/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CConnectionListC1Ev=0x08744434 _ZN15CConnectionListD1Ev=0x0805f374 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGRPMCtrl.h"

extern const CHBTraceInfo controllerInfo __asm__("d_09d7da18");
extern const char controllerFile[] __asm__("d_09981d8c");
extern const char queryText[] __asm__("d_09982164");
extern const char noQueryText[] __asm__("d_09982184");

void CGRPMCtrl::processQueryAllocation(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    const CGRPMMessage &message = event.message();
    trace.info(queryText);
    if (message.m_type == 8) {
        if (!m_44->setKind(m_44->kind()))
            hbAssertFailed(318, controllerFile);
        m_44->setReceiver(message.m_sender);
        CConnectionList list;
        if (m_28->connections(1, list)) {
            CHBMemoryStream stream;
            int i;
            for (i = 0; i < list.count(); i++) {
                CConnection *connection = list.at(i);
                stream << (unsigned char)(connection->address() >> 8);
                stream << (unsigned char)connection->address();
                stream << (unsigned char)(connection->source() >> 24);
                stream << (unsigned char)(connection->source() >> 16);
                stream << (unsigned char)connection->source();
                stream << (unsigned char)(connection->sink() >> 24);
                stream << (unsigned char)(connection->sink() >> 16);
                stream << (unsigned char)connection->sink();
                stream << (unsigned char)connection->state();
                for (int j = 0; j < connection->channels().count(); j++)
                    stream << connection->channels().at(j);
            }
            for (i = 0; i < list.count(); i++)
                delete list.at(i);
            if (!m_44->setAllocation(stream))
                hbAssertFailed(361, controllerFile);
            m_44->send();
        } else {
            m_44->setOpType(6);
            m_44->setData(1);
            m_44->send();
        }
    } else {
        hbAssertFailed(316, controllerFile);
        trace.error(noQueryText);
    }
}
