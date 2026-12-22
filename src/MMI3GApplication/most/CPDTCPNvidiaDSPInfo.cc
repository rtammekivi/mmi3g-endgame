/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6afc");
extern const char getText[] __asm__("d_095dbc7c");
extern const char statusText[] __asm__("d_095dbce0");
extern const char statusRoutingText[] __asm__("d_095dbd7c");
extern const char errorText[] __asm__("d_095dbdc8");
extern const char errorRoutingText[] __asm__("d_095dbe0c");
extern const char unsupportedText[] __asm__("d_095dbe4c");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CHBInputStream {
public:
    CHBInputStream &operator>>(unsigned char &value) __asm__("FUN_0805e960");
    CHBInputStream &operator>>(unsigned short &value) __asm__("FUN_0805e99c");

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

class CInfoProperty {
public:
    void setTarget(unsigned address) __asm__("FUN_08099c64");
    int setSource(unsigned char source) __asm__("FUN_09005e10");
    int setFormat(unsigned char format) __asm__("FUN_09005e68");
    int setMediaType(unsigned char mediaType) __asm__("FUN_09005ec4");
    int setPacketLength(unsigned short packetLength) __asm__("FUN_09005f1c");
    int setFrameLength(unsigned short frameLength) __asm__("FUN_09005f74");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    int send(int operation) __asm__("FUN_0809eb84");
};

class CMostDeviceRegistry {
public:
    CInfoProperty &property() { return *(CInfoProperty *)(m_0 + 7312); }

private:
    unsigned char m_0[16384];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processInfo(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873d504");

private:
    void readError(const CDSPMessage &message, unsigned char &code, CHBMemoryStream &data) __asm__("FUN_0873d48c");

    int m_0[21];
    CMostDeviceRegistry *m_84;
    int m_88[18];
    unsigned m_160;
};

void CPDTCPCommunicationNvidiaDSP::processInfo(const CDSPMessage &message, unsigned char operation)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char source;
    unsigned char format;
    unsigned char mediaType;
    unsigned short packetLength;
    unsigned short frameLength;
    unsigned char code;
    CHBMemoryStream errorData;
    CHBMemoryStream stream = message.data();
    CInfoProperty &property = m_84->property();
    switch (operation) {
    case 1:
        trace.error(getText);
        break;
    case 12:
        stream >> source;
        stream >> format;
        stream >> mediaType;
        stream >> packetLength;
        stream >> frameLength;
        trace.info(statusText, source, format, mediaType, packetLength, frameLength, m_160);
        if (!m_160) {
            trace.error(statusRoutingText);
        } else {
            property.setTarget(m_160);
            property.setSource(source);
            property.setFormat(format);
            property.setMediaType(mediaType);
            property.setPacketLength(packetLength);
            property.setFrameLength(frameLength);
            property.send(12);
        }
        break;
    case 15:
        readError(message, code, errorData);
        trace.warning(errorText, code, m_160);
        if (!m_160) {
            trace.error(errorRoutingText);
        } else {
            property.setTarget(m_160);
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
