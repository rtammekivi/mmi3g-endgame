/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CNvidiaDSPMessageC1Ev=0x0873a00c _ZN17CNvidiaDSPMessageC1ERKS_=0x0873a0c0 _ZN17CNvidiaDSPMessageD1Ev=0x0873a0e0 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo responseInfo __asm__("d_09cf6aa8");
extern const char controlResultText[] __asm__("s_095dc24c");
extern const char sourceFile[] __asm__("s_095dbefc");
extern const char controlDataText[] __asm__("s_095dc2a4");
extern const char controlErrorText[] __asm__("s_095dc2c8");
extern const char notForwardedText[] __asm__("s_095dc304");
extern const char unexpectedText[] __asm__("s_095dc328");
extern const char statusResultText[] __asm__("s_095dc364");
extern const char statusDataText[] __asm__("s_095dc3b8");
extern const char statusErrorText[] __asm__("s_095dc3d8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
const char *commandTypeName(int type) __asm__("FUN_0873d3b4");
const char *subfunctionName(int type) __asm__("FUN_0873d3ec");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
    CHBOutputStream &operator<<(const unsigned short &value) __asm__("FUN_0805e9ba");

private:
    int m_0;
};

class CHBInputStream {
public:
    CHBInputStream &operator>>(unsigned short &value) __asm__("FUN_0805e99c");

private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(const CHBMemoryStream &other);
    ~CHBMemoryStream();
    unsigned size() const { return m_16; }
    const unsigned char *data() const __asm__("FUN_0807d964");
    void append(const CHBMemoryStream &source, unsigned length) __asm__("FUN_0807db64");

private:
    int m_8[2];
    unsigned m_16;
    int m_20;
};

class CNvidiaDSPMessage {
public:
    CNvidiaDSPMessage();
    CNvidiaDSPMessage(const CNvidiaDSPMessage &other);
    ~CNvidiaDSPMessage();
    CHBMemoryStream data() const __asm__("FUN_0873cae4");
    void setData(const CHBMemoryStream &stream) __asm__("FUN_086f06ac");
    void setAddress(unsigned short address) __asm__("FUN_0873cac8");

    void setFunction(unsigned short function) { m_function = function; }
    void setOperation(unsigned char operation) { m_operation = operation; }

    int m_0[2];
    signed char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
    int m_16[61];
};

class CByteProperty {
public:
    unsigned char value() const __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CStreamProperty {
public:
    const CHBMemoryStream &value() const __asm__("FUN_0809baa4");

private:
    int m_0[17];
};

class CDTCPRequest {
public:
    unsigned char block() const { return m_548.value(); }
    unsigned char instance() const { return m_572.value(); }
    const CHBMemoryStream &data() const { return m_480.value(); }
    unsigned char getErrorCode() { return errorCode(); }
    int errorCode() __asm__("FUN_080b40c0");
    CHBMemoryStream getErrorData() __asm__("FUN_08409f90");

private:
    int m_0[120];
    CStreamProperty m_480;
    CByteProperty m_548;
    CByteProperty m_572;
};

class CLogDev {
public:
    CDTCPRequest *controlRequest() __asm__("FUN_08fe595c");
    CDTCPRequest *statusRequest() __asm__("FUN_08fe5970");
};

class CMostDeviceRegistry {
public:
    unsigned short address() const { return m_4 << 8 | m_5; }

private:
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
};

struct CDeviceState {
    int m_0[5];
    CMostDeviceRegistry *m_registry;
};

struct CLogDevReason {
    int m_reason;
    unsigned short m_key;
    unsigned short m_function;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processMOSTResponseFromRemoteDevice(const CLogDevReason &reason) __asm__("FUN_0873e4d0");

private:
    CLogDev *getByKey(unsigned short key) __asm__("FUN_0873e454");
    void send(CNvidiaDSPMessage &message) __asm__("FUN_0873cf1c");

    int m_0[16];
    CDeviceState m_64;
};

void CPDTCPCommunicationNvidiaDSP::processMOSTResponseFromRemoteDevice(const CLogDevReason &reason)
{
    CHBTrace trace(&responseInfo);
    CHBMemoryStream stream;
    CLogDev *device = getByKey(reason.m_key);
    unsigned short key = reason.m_key;
    CNvidiaDSPMessage message;
    CHBMemoryStream errorStream;
    switch (reason.m_function) {
    case 289: {
        CDTCPRequest *request = device->controlRequest();
        message.setAddress(key);
        message.setFunction(reason.m_function);
        if (reason.m_reason == 7) {
            message.m_operation = 12;
            stream << request->block();
            stream << request->instance();
            const CHBMemoryStream &data = request->data();
            stream.append(data, data.size());
            if (trace.isEnabled(64))
                trace.debug(controlResultText, key, request->block(), request->instance());
            if (data.size() <= 2)
                hbAssertFailed(500, sourceFile);
            else if (trace.isEnabled(64))
                trace.debug(controlDataText, commandTypeName(data.data()[0]), subfunctionName(data.data()[2]));
            message.setData(stream);
            send(message);
        } else if (reason.m_reason == 4) {
            message.setAddress(m_64.m_registry->address());
            message.setFunction(reason.m_function);
            message.setOperation(15);
            trace.info(controlErrorText, key);
            if (request->getErrorCode() == 32) {
                errorStream << request->getErrorCode();
                CHBMemoryStream errorData = request->getErrorData();
                errorStream.append(errorData, errorData.size());
                send(message);
            } else {
                trace.info(notForwardedText);
                errorStream << request->getErrorCode();
                errorStream << (unsigned char)66;
                errorStream << (unsigned char)0;
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(unexpectedText, reason.m_reason);
        }
        break;
    }
    case 290: {
        CDTCPRequest *request = device->statusRequest();
        message.setAddress(key);
        message.setFunction(reason.m_function);
        if (reason.m_reason == 7) {
            message.m_operation = 12;
            stream << request->block();
            stream << request->instance();
            const CHBMemoryStream &data = request->data();
            stream.append(data, data.size());
            if (trace.isEnabled(64))
                trace.debug(statusResultText, key, request->block(), request->instance());
            if (data.size() <= 2)
                hbAssertFailed(560, sourceFile);
            else if (trace.isEnabled(64))
                trace.debug(statusDataText, commandTypeName(data.data()[0]), subfunctionName(data.data()[2]));
            message.setData(stream);
            send(message);
        } else if (reason.m_reason == 4) {
            message.setAddress(m_64.m_registry->address());
            message.setFunction(reason.m_function);
            message.setOperation(15);
            trace.info(statusErrorText, key);
            if (request->getErrorCode() == 32) {
                errorStream << request->getErrorCode();
                CHBMemoryStream errorData = request->getErrorData();
                errorStream.append(errorData, errorData.size());
                send(message);
            } else {
                trace.info(notForwardedText);
                errorStream << request->getErrorCode();
                errorStream << (unsigned char)66;
                errorStream << (unsigned char)0;
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(unexpectedText, reason.m_reason);
        }
        break;
    }
    }
}
