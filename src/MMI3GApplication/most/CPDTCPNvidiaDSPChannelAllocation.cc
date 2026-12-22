/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CNvidiaDSPMessageC1Ev=0x0873a00c _ZN17CNvidiaDSPMessageD1Ev=0x0873a0e0 */
#include "CHBTrace.h"

extern const CHBTraceInfo allocationInfo __asm__("d_09cf6a84");
extern const char allocationText[] __asm__("d_095dbeac");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CHBInputStream {
public:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
};

class CNvidiaDSPMessage {
public:
    CNvidiaDSPMessage();
    ~CNvidiaDSPMessage();
    void setData(const CHBMemoryStream &stream) __asm__("FUN_086f06ac");
    void setHeader(signed char block, unsigned char instance, unsigned short function, unsigned char operation)
    {
        m_8 = block;
        m_9 = instance;
        m_10 = function;
        m_12 = operation;
    }

private:
    int m_0[2];
    signed char m_8;
    unsigned char m_9;
    unsigned short m_10;
    unsigned char m_12;
    int m_16[61];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void channelAllocation(unsigned char source, bool allocated) __asm__("FUN_0873d728");

private:
    void send(CNvidiaDSPMessage &message) __asm__("FUN_0873cf1c");
};

void CPDTCPCommunicationNvidiaDSP::channelAllocation(unsigned char source, bool allocated)
{
    CHBTrace trace(&allocationInfo);
    CNvidiaDSPMessage message;
    unsigned char operation = allocated ? 1 : 2;
    CHBMemoryStream stream;
    stream << operation;
    stream << source;
    trace.info(allocationText, operation, source);
    message.setHeader(-15, 1, 4005, 2);
    message.setData(stream);
    send(message);
}
