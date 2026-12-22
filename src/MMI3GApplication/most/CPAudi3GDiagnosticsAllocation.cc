/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo allocationInfo __asm__("d_09cf6cdc");
extern const char allocationText[] __asm__("d_095dfbb8");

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

void reportError(int kind, unsigned block, unsigned instance, unsigned char channel, unsigned long long channels, int first, int last) __asm__("FUN_09027a18");

class CPAudi3GDiagnostics {
public:
    void reportMultipleChannelAllocation(unsigned function, unsigned block, unsigned instance, unsigned char channel) __asm__("FUN_087494fc");

private:
    void store(const CHBMemoryStream &stream) __asm__("FUN_08749440");

    int m_0[24];
    unsigned m_96;
};

void CPAudi3GDiagnostics::reportMultipleChannelAllocation(unsigned function, unsigned block, unsigned instance, unsigned char channel)
{
    CHBTrace trace(&allocationInfo);
    trace.warning(allocationText);
    reportError(12, block, instance, channel, 0, 0, 0);
    CHBMemoryStream stream;
    stream << (unsigned char)2;
    stream << (unsigned char)(m_96 >> 16);
    stream << (unsigned char)(m_96 >> 8);
    stream << (unsigned char)m_96;
    stream << (unsigned char)(function >> 8);
    stream << (unsigned char)function;
    stream << (unsigned char)block;
    stream << (unsigned char)instance;
    stream << (unsigned char)channel;
    store(stream);
}
