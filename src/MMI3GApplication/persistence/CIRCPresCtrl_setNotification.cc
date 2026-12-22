/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN10CHBProcessC1Eii=0x08072668 _ZN10CHBChannelC1Eii=0x08073d1c _ZN10CHBChannelC1ERKS_=0x08073d42 _ZN11CMostHeaderC1Eiiiiii=0x0808d18c _ZN11CMostHeaderD1Ev=0x0808d21c _ZN11CMostPacketC1ERK11CMostHeaderRK12CDiagBusDataii=0x0808cd48 _ZN11CMostPacketD1Ev=0x0808cdc0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "MostMessage.h"

extern const CHBTraceInfo traceSetNotification __asm__("d_09d02ff0");
extern const char textSetNotification[] __asm__("s_096b4d8c");
extern const char textConnected[] __asm__("s_096b4dac");
extern const char textDataSize[] __asm__("s_096b4de0");
extern const char roleMostControl[] __asm__("s_096b4e10");
extern const char textRoles[] __asm__("s_096b4e20");
extern const char textSubSystem[] __asm__("s_096b4e54");
extern const char textThread[] __asm__("s_096b4e84");

int CIRCPresCtrl::setNotification(unsigned short device, unsigned short function, const unsigned char mode)
{
    CHBTrace trace(&traceSetNotification);
    trace.info(textSetNotification);
    if (m_device->isConnected()) {
        trace.info(textConnected);
        CDiagBusData data;
        unsigned char value = 0;
        data.stream().write(&mode, 1);
        value = device >> 8;
        data.stream().write(&value, 1);
        value = device;
        data.stream().write(&value, 1);
        value = function >> 8;
        data.stream().write(&value, 1);
        value = function;
        data.stream().write(&value, 1);
        int block = m_device->block();
        int instance = m_device->instance();
        unsigned short size = data.size();
        if (data.size() <= 0x7fff) {
            trace.info(textDataSize);
            CHBStringList components;
            findRoles(CHBString(roleMostControl), components);
            if (components.size() == 1) {
                trace.info(textRoles);
                CHBString component(components.at(0));
                CHBChannel channel(findChannel(component.text(), roleMostControl));
                unsigned short thread = channel.id();
                if (trace.isEnabled(64))
                    trace.debug(textSubSystem, component.text());
                trace.info(textThread, thread);
                CMostHeader header(device, block, instance, 1, 0, size);
                CHBMessage *message = CMostPacket(header, data, 0, 0xff).createMessage();
                CHBProcess process(thread, 0);
                CHBChannel target(m_device->id(), 0);
                message->send(process, target);
                return 1;
            }
        }
    }
    return 0;
}
