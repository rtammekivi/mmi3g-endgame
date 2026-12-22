/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CNvidiaDSPMessageC1Ev=0x0873a00c _ZN17CNvidiaDSPMessageD1Ev=0x0873a0e0 */
#include "CHBTrace.h"

extern const CHBTraceInfo processInfo __asm__("d_09cf6ab4");
extern const char sourceFile[] __asm__("d_095dbefc");
extern const char controlText[] __asm__("d_095dcfc4");
extern const char controlBytesText[] __asm__("d_095dd030");
extern const char shortMessageText[] __asm__("d_095dd04c");
extern const char statusText[] __asm__("d_095dd088");
extern const char statusBytesText[] __asm__("d_095dd0f4");
extern const char startProcessText[] __asm__("d_095dd114");
extern const char contentKeyText[] __asm__("d_095dd16c");
extern const char blockText[] __asm__("d_095dd1a0");
extern const char instanceText[] __asm__("d_095dd1b4");
extern const char sourceText[] __asm__("d_095dd1c8");
extern const char sinkText[] __asm__("d_095dd1dc");
extern const char packetFormatText[] __asm__("d_095dd1f0");
extern const char mediaTypeText[] __asm__("d_095dd208");
extern const char packetLengthText[] __asm__("d_095dd21c");
extern const char frameSizeText[] __asm__("d_095dd230");
extern const char addressText[] __asm__("d_095dd24c");
extern const char cipherStatusText[] __asm__("d_095dd264");
extern const char infoText[] __asm__("d_095dd2b8");
extern const char identificationText[] __asm__("d_095dd304");
extern const char unhandledText[] __asm__("d_095dd340");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
const char *dtcpCommandName(unsigned char command) __asm__("FUN_0873d3b4");
const char *dtcpLabelName(unsigned char label) __asm__("FUN_0873d3ec");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
    CHBOutputStream &operator<<(const unsigned short &value) __asm__("FUN_0805e9ba");

private:
    int m_0;
};

class CHBInputStream {
private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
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
    ~CNvidiaDSPMessage();
    void setData(const CHBMemoryStream &stream) __asm__("FUN_086f06ac");
    void setData(const unsigned char *data, unsigned char length) __asm__("FUN_0873a02c");

    int m_0[2];
    unsigned char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
    int m_16[61];
};

struct CDeviceInfo {
    unsigned short key() const { return m_key; }

    int m_reason;
    unsigned short m_key;
    unsigned short m_function;
    int m_8[2];
    int m_address;
};

class CMostProperty {
public:
    void setAddress(int address) __asm__("FUN_08099c64");

private:
    int m_0;
};

class CStartProcessProperty : public CMostProperty {
public:
    unsigned char block() __asm__("FUN_09004de4");
    unsigned char instance() __asm__("FUN_09004e00");
};

class CControlProperty : public CMostProperty {
public:
    unsigned char block() __asm__("FUN_09005200");
    unsigned char instance() __asm__("FUN_0900521c");
    const CHBMemoryStream &message() __asm__("FUN_09005238");
};

class CStatusProperty : public CMostProperty {
public:
    unsigned char block() __asm__("FUN_09005678");
    unsigned char instance() __asm__("FUN_09005694");
    const CHBMemoryStream &message() __asm__("FUN_090056b0");
};

class CCipherStatusProperty : public CMostProperty {
public:
    unsigned char channel() __asm__("FUN_09005a04");
};

class CInfoProperty : public CMostProperty {
public:
    unsigned char channel() __asm__("FUN_09005df4");
};

class CContentKeyProperty : public CMostProperty {
public:
    unsigned char block() __asm__("FUN_09006388");
    unsigned char instance() __asm__("FUN_090063a4");
    unsigned char source() __asm__("FUN_090063c0");
    unsigned char sink() __asm__("FUN_090063dc");
    int packetFormat() __asm__("FUN_090063f8");
    unsigned char mediaType() __asm__("FUN_09006414");
    unsigned short packetLength() __asm__("FUN_09006430");
    unsigned short frameSize() __asm__("FUN_0900644c");
};

class CMostDeviceRegistry {
public:
    unsigned short key() const { return m_4 << 8 | m_5; }
    int instance() const { return m_5; }

    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    char m_6[5434];
    CStartProcessProperty m_5440;
    char m_5444[400];
    CControlProperty m_5844;
    char m_5848[516];
    CStatusProperty m_6364;
    char m_6368[516];
    CCipherStatusProperty m_6884;
    char m_6888[424];
    CInfoProperty m_7312;
    char m_7316[448];
    CContentKeyProperty m_7764;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processMOSTDeviceInfo(const CDeviceInfo &info) __asm__("FUN_0874053c");

private:
    void insertRoute(int block, int instance, int function, int address) __asm__("FUN_087404c0");
    void allocateChannel(int block, int instance) __asm__("FUN_0873ee88");
    void changeDevice(unsigned short key) __asm__("FUN_0873edfc");
    void send(CNvidiaDSPMessage &message) __asm__("FUN_0873cf1c");

    int m_0[21];
    CMostDeviceRegistry *m_84;
    int m_88[17];
    int m_156;
    int m_160;
};

void CPDTCPCommunicationNvidiaDSP::processMOSTDeviceInfo(const CDeviceInfo &info)
{
    CHBTrace trace(&processInfo);
    CNvidiaDSPMessage message;
    CHBMemoryStream stream;
    unsigned char block;
    unsigned char instance;
    switch (info.m_function) {
    case 289:
        if (info.m_reason != 8) {
            hbAssertFailed(623, sourceFile);
        } else {
            m_84->m_5844.setAddress(info.m_address);
            unsigned char block;
            unsigned char instance;
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 2;
            CControlProperty &property = m_84->m_5844;
            block = property.block();
            instance = property.instance();
            insertRoute(block, instance, info.m_function, info.m_address);
            allocateChannel(block, instance);
            stream << block;
            stream << instance;
            if (trace.isEnabled(64))
                trace.debug(controlText, block, instance, info.m_address);
            const CHBMemoryStream &source = property.message();
            stream.append(source, source.size());
            if (source.size() > 2) {
                if (trace.isEnabled(64)) {
                    const char *command = dtcpCommandName(source.data()[0]);
                    const char *label = dtcpLabelName(source.data()[2]);
                    trace.debug(controlBytesText, command, label);
                }
            } else {
                trace.warning(shortMessageText);
            }
            message.setData(stream.data(), stream.size());
            send(message);
        }
        break;
    case 290:
        if (info.m_reason != 8) {
            hbAssertFailed(675, sourceFile);
        } else {
            m_84->m_6364.setAddress(info.m_address);
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 2;
            CStatusProperty &property = m_84->m_6364;
            block = property.block();
            instance = property.instance();
            insertRoute(block, instance, info.m_function, info.m_address);
            allocateChannel(block, instance);
            stream << block;
            stream << instance;
            if (trace.isEnabled(64))
                trace.debug(statusText, block, instance, info.m_address);
            const CHBMemoryStream &source = property.message();
            stream.append(source, source.size());
            if (source.size() > 2) {
                if (trace.isEnabled(64)) {
                    const char *command = dtcpCommandName(source.data()[0]);
                    const char *label = dtcpLabelName(source.data()[2]);
                    trace.debug(statusBytesText, command, label);
                }
            } else {
                trace.warning(shortMessageText);
            }
            message.setData(stream);
            send(message);
        }
        break;
    case 288:
        if (info.m_reason != 8) {
            hbAssertFailed(724, sourceFile);
        } else {
            m_84->m_5440.setAddress(info.m_address);
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 2;
            CStartProcessProperty &property = m_84->m_5440;
            block = property.block();
            instance = property.instance();
            insertRoute(block, instance, info.m_function, info.m_address);
            int target = 201;
            if (block != target || m_84->instance() != instance)
                allocateChannel(block, instance);
            trace.info(startProcessText, block, instance);
            stream << block;
            stream << instance;
            message.setData(stream);
            send(message);
        }
        break;
    case 293:
        if (info.m_reason != 8) {
            hbAssertFailed(759, sourceFile);
        } else {
            m_84->m_7764.setAddress(info.m_address);
            if (m_84->key() != info.key())
                changeDevice(info.key());
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 2;
            CContentKeyProperty &property = m_84->m_7764;
            block = property.block();
            instance = property.instance();
            unsigned char source = property.source();
            unsigned char sink = property.sink();
            unsigned char packetFormat = property.packetFormat();
            unsigned char mediaType = property.mediaType();
            unsigned short packetLength = property.packetLength();
            unsigned short frameSize = property.frameSize();
            insertRoute(block, instance, info.m_function, info.m_address);
            stream << block;
            stream << instance;
            stream << source;
            stream << sink;
            stream << packetFormat;
            stream << mediaType;
            stream << packetLength;
            stream << frameSize;
            trace.info(contentKeyText);
            trace.info(blockText, block);
            trace.info(instanceText, instance);
            trace.info(sourceText, source);
            trace.info(sinkText, sink);
            trace.info(packetFormatText, packetFormat);
            trace.info(mediaTypeText, mediaType);
            trace.info(packetLengthText, packetLength);
            trace.info(frameSizeText, frameSize);
            if (trace.isEnabled(64))
                trace.debug(addressText, info.m_address);
            message.setData(stream);
            send(message);
        }
        break;
    case 291:
        if (info.m_reason != 1) {
            hbAssertFailed(815, sourceFile);
        } else {
            m_84->m_6884.setAddress(info.m_address);
            m_156 = info.m_address;
            if (m_84->key() != info.key())
                changeDevice(info.key());
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 1;
            CCipherStatusProperty &property = m_84->m_6884;
            unsigned char channel = property.channel();
            trace.info(cipherStatusText, channel, m_156);
            stream << channel;
            message.setData(stream);
            send(message);
        }
        break;
    case 292:
        if (info.m_reason != 1) {
            hbAssertFailed(845, sourceFile);
        } else {
            m_84->m_7312.setAddress(info.m_address);
            m_160 = info.m_address;
            if (m_84->key() != info.key())
                changeDevice(info.key());
            message.m_block = m_84->m_4;
            message.m_instance = m_84->m_5;
            message.m_function = info.m_function;
            message.m_operation = 1;
            CInfoProperty &property = m_84->m_7312;
            unsigned char channel = property.channel();
            trace.info(infoText, channel, m_160);
            stream << channel;
            message.setData(stream);
            send(message);
        }
        break;
    case 3293:
        trace.info(identificationText);
        break;
    default:
        trace.error(unhandledText, info.m_function);
        break;
    }
}
