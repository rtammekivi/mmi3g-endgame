/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncResourceDescriptors.h"

extern const CHBTraceInfo sinkDescriptorInfo __asm__("d_09d7dac8");
extern const char sinkDescriptionText[] __asm__("d_09984830");
void splitDescriptorKey(unsigned key, unsigned short &address, unsigned char &index) __asm__("FUN_0904a7a2");

int CGSyncChannelResourceDescriptor::serialize(unsigned char *data, int size)
{
    int result = -1;
    if (size >= (unsigned char)m_channels.count() + 2 && data) {
        data[0] = m_delay;
        data[1] = m_channels.count();
        for (unsigned i = 0; i < data[1]; i++)
            data[2 + i] = m_channels[i];
        result = (unsigned char)m_channels.count() + 2;
    }
    return result;
}

int CGSyncSinkResourceDescriptor::serialize(unsigned char *data, int size)
{
    int result = -1;
    int valid = size > 5 && data;
    if (valid) {
        unsigned short address;
        splitDescriptorKey(m_sourceKey, address, data[2]);
        data[0] = address >> 8;
        data[1] = address;
        splitDescriptorKey(m_sinkKey, address, data[5]);
        data[3] = address >> 8;
        data[4] = address;
        result = 6;
    }
    return result;
}

void CGSyncSinkResourceDescriptor::printDescription()
{
    CHBTrace trace(&sinkDescriptorInfo);
    trace.info(sinkDescriptionText, m_sourceKey, m_sinkKey, quantity());
}
