/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo toMOSTInfo __asm__("d_09cf6b14");
extern const char startResultText[] __asm__("d_095dc7f4");
extern const char localStartResultText[] __asm__("d_095dc848");
extern const char resultText[] __asm__("d_095dc89c");
extern const char resultRoutingText[] __asm__("d_095dc900");
extern const char errorText[] __asm__("d_095dc964");
extern const char errorRoutingText[] __asm__("d_095dc9ac");
extern const char unsupportedText[] __asm__("d_095dc9f0");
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

class CControlProperty {
public:
    void setTarget(unsigned address) __asm__("FUN_08099c64");
    int setBlock(unsigned char block) __asm__("FUN_09005254");
    int setInstance(unsigned char instance) __asm__("FUN_090052ac");
    int setData(const CHBMemoryStream &data) __asm__("FUN_09005304");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    int send(int operation) __asm__("FUN_080ac1f0");
};

class CControlRequest {
public:
    int setBlock(unsigned char block) __asm__("FUN_0873c878");
    int setInstance(unsigned char instance) __asm__("FUN_0873c8d0");
    int setData(const CHBMemoryStream &data) __asm__("FUN_0873c928");
    int prepare() __asm__("FUN_08fe49f0");
    int send(int operation) __asm__("FUN_08c65774");
};

class CLogDev {
public:
    CControlRequest *request() __asm__("FUN_08fe595c");
};

class CMostDeviceRegistry {
public:
    CControlProperty &property() { return *(CControlProperty *)(m_0 + 5844); }
    unsigned char instance() const { return m_0[5]; }

private:
    unsigned char m_0[16384];
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processControl(const CDSPMessage &message, unsigned char operation) __asm__("FUN_0873f85c");

private:
    void readError(const CDSPMessage &message, unsigned char &code, CHBMemoryStream &data) __asm__("FUN_0873d48c");
    unsigned getRouting(unsigned char block, unsigned char instance, unsigned short function) __asm__("FUN_0873f444");
    CLogDev *getByFunction(unsigned char block, unsigned char instance) __asm__("FUN_0873e144");

    int m_0[21];
    CMostDeviceRegistry *m_84;
};

void CPDTCPCommunicationNvidiaDSP::processControl(const CDSPMessage &message, unsigned char operation)
{
    CHBTrace trace(&toMOSTInfo);
    unsigned char block;
    unsigned char instance;
    CHBMemoryStream data;
    unsigned char value;
    CHBMemoryStream stream = message.data();
    unsigned char code;
    CHBMemoryStream errorData;
    CControlProperty &property = m_84->property();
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
            CControlRequest *request = getByFunction(message.m_block, message.m_instance)->request();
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
            hbAssertFailed(1109, sourceFile);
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
