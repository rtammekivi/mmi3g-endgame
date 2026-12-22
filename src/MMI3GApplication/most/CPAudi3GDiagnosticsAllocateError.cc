/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo diagnosticsInfo __asm__("d_09cf6cdc");
extern const char errorText[] __asm__("d_095dfc58");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_4[3];
};

class CHBInputStream {
public:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    unsigned size() const { return m_16; }

private:
    unsigned m_16;
    int m_20;
};

void reportError(int kind, unsigned char block, unsigned char instance, unsigned char channel, unsigned long long channels, int first, int last) __asm__("FUN_09027a18");

class CDiagnosticsSlave {
public:
    int errorCode(int error) __asm__("FUN_09041690");
};

class CPAudi3GDiagnostics : public CDiagnosticsSlave {
public:
    void reportMOSTAllocateError(int type, int error, unsigned device, unsigned char block, unsigned char instance, unsigned char channel) __asm__("FUN_08749958");

private:
    void store(const CHBMemoryStream &stream) __asm__("FUN_08749440");

    int m_0[24];
    unsigned m_96;
};

void CPAudi3GDiagnostics::reportMOSTAllocateError(int type, int error, unsigned device, unsigned char block, unsigned char instance, unsigned char channel)
{
    CHBTrace trace(&diagnosticsInfo);
    trace.warning(errorText, block, instance, channel, device, type);
    reportError(3, block, instance, channel, 0, 0, 0);
    int code = errorCode(error);
    CHBMemoryStream stream;
    if (type == 32) {
        switch (code) {
        case 18:
            stream << (unsigned char)16;
            break;
        case 19:
            stream << (unsigned char)17;
            break;
        case 32:
            stream << (unsigned char)18;
            break;
        case 64:
            stream << (unsigned char)19;
            break;
        case 128:
            stream << (unsigned char)20;
            break;
        }
        if (stream.size()) {
            stream << (unsigned char)(m_96 >> 16);
            stream << (unsigned char)(m_96 >> 8);
            stream << (unsigned char)m_96;
            stream << (unsigned char)(device >> 8);
            stream << (unsigned char)device;
            stream << (unsigned char)block;
            stream << (unsigned char)instance;
            stream << (unsigned char)channel;
            store(stream);
        }
    }
}
