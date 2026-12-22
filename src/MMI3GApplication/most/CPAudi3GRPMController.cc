/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CConnectionListC1Ev=0x08744434 _ZN15CConnectionListD1Ev=0x0805f374 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGRPMCtrl.h"

extern const CHBTraceInfo controllerInfo __asm__("d_09cf6c8c");
extern const char updateText[] __asm__("d_095df434");

class CPAudi3GRPMController : public CGRPMCtrl {
public:
    void updateSyncConnectionTable() __asm__("FUN_08744454");
};

void CPAudi3GRPMController::updateSyncConnectionTable()
{
    CHBTrace trace(&controllerInfo);
    trace.info(updateText);
    CConnectionList list;
    if (m_28->connections(1, list)) {
        CHBMemoryStream stream;
        int i;
        for (i = 0; i < list.count(); i++) {
            CConnection *connection = list.at(i);
            stream << (unsigned char)(connection->source() >> 24);
            stream << (unsigned char)(connection->source() >> 16);
            stream << (unsigned char)connection->source();
            stream << (unsigned char)(connection->sink() >> 24);
            stream << (unsigned char)(connection->sink() >> 16);
            stream << (unsigned char)connection->sink();
            stream << (unsigned char)connection->state();
            stream << (unsigned char)connection->channels().count();
            for (int j = 0; j < connection->channels().count(); j++)
                stream << connection->channels().at(j);
        }
        for (i = 0; i < list.count(); i++)
            delete list.at(i);
    }
}
