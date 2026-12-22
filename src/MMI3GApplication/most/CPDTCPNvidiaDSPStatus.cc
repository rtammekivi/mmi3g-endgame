/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6b08");
extern const char startResultText[] __asm__("d_095dc590");
extern const char localStartResultText[] __asm__("d_095dc5e0");
extern const char resultText[] __asm__("d_095dc634");
extern const char resultRoutingText[] __asm__("d_095dc69c");
extern const char errorText[] __asm__("d_095dc700");
extern const char errorRoutingText[] __asm__("d_095dc744");
extern const char unsupportedText[] __asm__("d_095dc788");
extern const char sourceFile[] __asm__("d_095dbefc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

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
    unsigned size() const { return ((const int *)this)[4]; }
};

struct CDSPMessage {
    CHBMemoryStream data() const __asm__("FUN_0873cae4");

    int m_0[2];
    unsigned char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
};

class CStatusProperty {
public:
    void setTarget(unsigned address) __asm__("FUN_08099c64");
    int setBlock(unsigned char block) __asm__("FUN_090056cc");
    int setInstance(unsigned char instance) __asm__("FUN_09005724");
    int setData(const CHBMemoryStream &data) __asm__("FUN_0900577c");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    int send(int operation) __asm__("FUN_080ac1f0");
};

class CStatusRequest {
public:
    int setBlock(unsigned char block) __asm__("FUN_0873c980");
    int setInstance(unsigned char instance) __asm__("FUN_0873c9d8");
    int setData(const CHBMemoryStream &data) __asm__("FUN_0873ca30");
    int prepare() __asm__("FUN_08fe4dd0");
    int send(int operation) __asm__("FUN_08c65774");
};

class CLogDev {
public:
    CStatusRequest *request() __asm__("FUN_08fe5970");
};

class CMostDeviceRegistry {
public:
    CStatusProperty &property() { return *(CStatusProperty *)(m_0 + 6364); }
    unsigned char instance() const { return m_0[5]; }

private:
    unsigned char m_0[16384];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processStatus(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873f4e8");

private:
    void readError(const CDSPMessage &message, unsigned char &code, CHBMemoryStream &data) __asm__("FUN_0873d48c");
    unsigned getRouting(unsigned char block, unsigned char instance, unsigned short function) __asm__("FUN_0873f444");
    CLogDev *getByFunction(unsigned char block, unsigned char instance) __asm__("FUN_0873e144");

    int m_0[21];
    CMostDeviceRegistry *m_84;
};

void CPDTCPCommunicationNvidiaDSP::processStatus(const CDSPMessage &message, unsigned char operation)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char block;
    unsigned char instance;
    unsigned char code;
    CHBMemoryStream errorData;
    CHBMemoryStream data;
    CHBMemoryStream stream = message.data();
    unsigned char value;
    CStatusProperty &property = m_84->property();
    unsigned address;
    switch (operation) {
    case 2:
        stream >> block;
        stream >> instance;
        {
            CHBMemoryStream &input = stream;
            for (unsigned char i = 0; i < input.size() - 2; i++) {
                input >> value;
                data << value;
            }
        }
        trace.info(startResultText, block, instance);
        if (message.m_block != 201 || message.m_instance != m_84->instance()) {
            CStatusRequest *request = getByFunction(message.m_block, message.m_instance)->request();
            request->setBlock(block);
            request->setInstance(instance);
            request->setData(data);
            request->prepare();
            request->send(2);
        } else {
            trace.error(localStartResultText);
        }
        break;
    case 12:
        stream >> block;
        stream >> instance;
        {
            CHBMemoryStream &input = stream;
            for (unsigned char i = 0; i < input.size() - 2; i++) {
                input >> value;
                data << value;
            }
        }
        if (data.size() <= 2)
            hbAssertFailed(1213, sourceFile);
        address = getRouting(block, instance, message.m_function);
        trace.info(resultText, block, instance, address);
        if (!address) {
            trace.error(resultRoutingText, block, instance);
        } else {
            property.setTarget(address);
            property.setBlock(block);
            property.setInstance(instance);
            property.setData(data);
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
