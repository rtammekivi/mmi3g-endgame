/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CNavLocationSetC2Ev=0x08e3a158 _ZN21CLILocationDescriptorC1EPK21SLILocationDescriptor=0x08e59b6c _ZTV21CLILocationDescriptor=0x0986d324 */
#include "CHBTrace.h"
#include "CNavDataBuffer.h"

#pragma interface

extern const CHBTraceInfo locationDescriptorTrace __asm__("d_09d11394");
extern const char locationDescriptorError[] __asm__("s_0986d340");

struct SLILocationDescriptor {
    enum { MAX_SIZE = 65536 };

    int m_size;
    char m_data[1];
};

class CNavLocationSet {
public:
    CNavLocationSet();
    virtual ~CNavLocationSet();
    void read() __asm__("FUN_08e3a308");

protected:
    int m_4[16];
    CNavDataBuffer m_buffer;
};

class CLILocationDescriptor : public CNavLocationSet {
public:
    CLILocationDescriptor(const SLILocationDescriptor *descriptor);
    virtual ~CLILocationDescriptor();
};

CLILocationDescriptor::CLILocationDescriptor(const SLILocationDescriptor *descriptor)
{
    CHBTrace trace(&locationDescriptorTrace);
    const int *data = &descriptor->m_size;
    int size = *data++;
    if (size > 0 && size <= SLILocationDescriptor::MAX_SIZE) {
        if (m_buffer.store(data, size))
            read();
    } else if (size != 0)
        trace.warning(locationDescriptorError, size);
}
