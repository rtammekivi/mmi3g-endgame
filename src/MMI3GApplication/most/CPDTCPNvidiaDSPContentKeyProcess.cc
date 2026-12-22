/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6ae4");
extern const char startResultText[] __asm__("d_095dcc9c");
extern const char resultText[] __asm__("d_095dcd14");
extern const char resultRoutingText[] __asm__("d_095dcd80");
extern const char errorText[] __asm__("d_095dcdec");
extern const char errorRoutingText[] __asm__("d_095dce3c");
extern const char unsupportedText[] __asm__("d_095dce8c");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CHBInputStream {
public:
    CHBInputStream &operator>>(unsigned char &value) __asm__("FUN_0805e960");

private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
};

struct CDSPMessage {
    CHBMemoryStream data() const __asm__("FUN_0873cae4");

    int m_0[2];
    signed char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

class CContentKeyProcessProperty {
public:
    void setTarget(unsigned address) __asm__("FUN_08099c64");
    int setBlock(unsigned char block) __asm__("FUN_09006468");
    int setInstance(unsigned char instance) __asm__("FUN_090064c0");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    int send(int operation) __asm__("FUN_080ac1f0");
};

class CMostDeviceRegistry {
public:
    CContentKeyProcessProperty &property() { return *(CContentKeyProcessProperty *)(m_0 + 7764); }

private:
    unsigned char m_0[16384];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processContentKeyProcess(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873fdc0");

private:
    void readError(const CDSPMessage &message, unsigned char &code, CHBMemoryStream &data) __asm__("FUN_0873d48c");
    unsigned getRouting(unsigned char block, unsigned char instance, unsigned short function) __asm__("FUN_0873f444");

    int m_0[21];
    CMostDeviceRegistry *m_84;
};

void CPDTCPCommunicationNvidiaDSP::processContentKeyProcess(const CDSPMessage &message, unsigned char operation)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char block = 0;
    unsigned char instance = 0;
    CHBMemoryStream stream = message.data();
    unsigned char code;
    CHBMemoryStream errorData;
    CContentKeyProcessProperty &property = m_84->property();
    unsigned address;
    switch (operation) {
    case 2:
        trace.error(startResultText);
        break;
    case 12:
        stream >> block;
        stream >> instance;
        address = getRouting(block, instance, message.m_function);
        trace.info(resultText, block, instance, address);
        if (!address) {
            trace.error(resultRoutingText, block, instance);
        } else {
            property.setTarget(address);
            property.setBlock(block);
            property.setInstance(instance);
            property.send(12);
        }
        break;
    case 15:
        readError(message, code, errorData);
        address = getRouting(message.m_block, message.m_instance, message.m_function);
        trace.warning(errorText, code, address);
        if (!address) {
            trace.error(errorRoutingText);
        } else {
            property.setTarget(address);
            property.setErrorCode(code);
            property.setErrorData(errorData);
            property.send(15);
        }
        break;
    default:
        trace.error(unsupportedText, operation);
        break;
    }
}
