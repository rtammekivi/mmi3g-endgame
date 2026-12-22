/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6af0");
extern const char getText[] __asm__("d_095dbfe8");
extern const char localGetText[] __asm__("d_095dc020");
extern const char statusText[] __asm__("d_095dc06c");
extern const char statusRoutingText[] __asm__("d_095dc0fc");
extern const char errorText[] __asm__("d_095dc150");
extern const char errorRoutingText[] __asm__("d_095dc19c");
extern const char unsupportedText[] __asm__("d_095dc1e4");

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
    unsigned char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

class CCipherStatusProperty {
public:
    void setTarget(unsigned address) __asm__("FUN_08099c64");
    int setSource(unsigned char source) __asm__("FUN_09005a20");
    int setState(unsigned char state) __asm__("FUN_09005a78");
    int setKeys(unsigned char keys) __asm__("FUN_09005ad4");
    int setCipherError(unsigned char cipherError) __asm__("FUN_09005b2c");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    int send(int operation) __asm__("FUN_0809eb84");
};

class CCipherStatusRequest {
public:
    int setSource(unsigned char source) __asm__("FUN_0873ca88");
    int prepare() __asm__("FUN_08fe50c4");
    int send(int operation) __asm__("FUN_08c5ae20");
};

class CLogDev {
public:
    CCipherStatusRequest *request() __asm__("FUN_08fe5984");
};

class CMostDeviceRegistry {
public:
    CCipherStatusProperty &property() { return *(CCipherStatusProperty *)(m_0 + 6884); }
    unsigned char instance() const { return m_0[5]; }

private:
    unsigned char m_0[16384];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processCipherStatus(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873e1c4");

private:
    void readError(const CDSPMessage &message, unsigned char &code, CHBMemoryStream &data) __asm__("FUN_0873d48c");
    CLogDev *getByFunction(unsigned char block, unsigned char instance) __asm__("FUN_0873e144");

    int m_0[21];
    CMostDeviceRegistry *m_84;
    int m_88[17];
    unsigned m_156;
};

void CPDTCPCommunicationNvidiaDSP::processCipherStatus(const CDSPMessage &message, unsigned char operation)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char source;
    unsigned char state;
    unsigned char keys;
    unsigned char cipherError;
    unsigned char code;
    CHBMemoryStream errorData;
    CHBMemoryStream stream = message.data();
    CCipherStatusProperty &property = m_84->property();
    switch (operation) {
    case 1:
        stream >> source;
        trace.info(getText, source);
        if (message.m_block != 201 || message.m_instance != m_84->instance()) {
            CCipherStatusRequest *request = getByFunction(message.m_block, message.m_instance)->request();
            request->setSource(source);
            request->prepare();
            request->send(1);
        } else {
            trace.error(localGetText);
        }
        break;
    case 12:
        stream >> source;
        stream >> state;
        stream >> keys;
        stream >> cipherError;
        trace.info(statusText, source, state, keys, cipherError, m_156);
        if (!m_156) {
            trace.error(statusRoutingText);
        } else {
            property.setTarget(m_156);
            property.setSource(source);
            property.setState(state);
            property.setKeys(keys);
            property.setCipherError(cipherError);
            property.send(12);
        }
        break;
    case 15:
        readError(message, code, errorData);
        trace.warning(errorText, code, m_156);
        if (!m_156) {
            trace.error(errorRoutingText);
        } else {
            property.setTarget(m_156);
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
