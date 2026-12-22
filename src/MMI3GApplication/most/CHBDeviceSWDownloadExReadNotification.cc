/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN11CMostHeaderC1ERKS_=0x0808cd84 _ZN11CMostHeaderC1ERK12CMostAddressRK15CHBMemoryStreamii=0x0808cd48 _ZN11CMostHeaderD1Ev=0x0808cdc0 _ZN12CMostAddressC1Etiiiit=0x0808d18c _ZN12CMostAddressD1Ev=0x0808d21c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo notificationInfo __asm__("d_09cf7688");
extern const char sourceFile[] __asm__("d_095e4fd4");
extern const char msgWriteError[] __asm__("d_095e4ff0");
extern const char msgReadError[] __asm__("d_095e5010");
extern const char msgGetError[] __asm__("d_095e5030");
extern const char msgCalled[] __asm__("d_095e5058");
extern const char msgNotificationError[] __asm__("d_095e5084");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbThreadId() __asm__("FUN_08083014");

class CHBInputStream {
public:
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual int read(void *data, int size);
};

class CHBOutputStream {
public:
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual int write(const void *data, int size);
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    int size() const { return m_16; }

private:
    int m_8[2];
    int m_16;
    int m_20;
};

class CMostAddress {
public:
    CMostAddress(unsigned short device, int block, int instance, int function, int operation, unsigned short length);
    ~CMostAddress();

private:
    int m_0[3];
};

class CMostHeader {
public:
    CMostHeader(const CMostHeader &other);
    CMostHeader(const CMostAddress &address, const CHBMemoryStream &data, int first, int segment);
    ~CMostHeader();
    unsigned char operation() const { return m_operation; }
    unsigned short sender() const { return m_1 | m_0 << 8; }
    unsigned short length() const { return m_lengthLow | m_lengthHigh << 8; }

    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_operation;
    unsigned char m_lengthHigh;
    unsigned char m_lengthLow;
    CHBMemoryStream m_data;
    int m_36[2];
};

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);
    ~CHBThreadAddress() {}

private:
    int m_0[2];
};

class CHBQueueAddress {
public:
    CHBQueueAddress(unsigned short queue, int process);
    ~CHBQueueAddress() {}

private:
    int m_0[2];
};

class CMostMessage {
public:
    unsigned address() const { return m_40.sender() | m_24 << 16; }
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");

    int m_0[6];
    unsigned short m_24;
    int m_28[3];
    CMostHeader m_40;
};

CMostMessage *createReply(const CMostHeader &header) __asm__("FUN_08065548");

class CMostFunction {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int readNotification(unsigned char type, unsigned address);
    virtual int readNotificationGet(unsigned address);
    virtual void v6();
    virtual int hasNotification();
};

struct CMostFunctionEntry {
    int m_0;
    CMostFunction *m_function;
};

class CMostFunctionMap {
public:
    int find(const unsigned short &key) const __asm__("FUN_0808ffc0");
    CMostFunction *const &operator[](int index) const __asm__("FUN_0808ee4c");
    CMostFunctionEntry &at(int index) __asm__("FUN_0808ee14");

private:
    int m_0[7];
};

class CHBDeviceSWDownloadEx {
public:
    void readNotification(const CMostMessage &message) __asm__("FUN_087673e0");

private:
    int m_0;
    unsigned char m_block;
    unsigned char m_instance;
    int m_8[6];
    CMostFunctionMap m_32;
};

inline int isFunctionType(unsigned char type)
{
    return type == 1 || type == 3;
}

inline int isSetOrFunctionType(unsigned char type)
{
    return type == 0 || type == 1 || type == 3;
}

inline int isAllType(unsigned char type)
{
    return type == 0 || type == 2;
}

inline int isInvalidAllType(unsigned char type)
{
    return type != 0 && type != 2;
}

inline void readChecked(CHBTrace &trace, CHBInputStream &stream, unsigned char &value)
{
    if (stream.read(&value, 1) != 1)
        trace.error(msgReadError);
}

inline void writeChecked(CHBTrace &trace, CHBOutputStream &stream, const unsigned char &value)
{
    if (stream.write(&value, 1) != 1)
        trace.error(msgWriteError);
}

inline int readByte(CHBInputStream &stream, unsigned char &value)
{
    return stream.read(&value, 1);
}

inline void writeByte(CHBOutputStream &stream, const unsigned char &value)
{
    stream.write(&value, 1);
}

void CHBDeviceSWDownloadEx::readNotification(const CMostMessage &message)
{
    CHBTrace trace(&notificationInfo);
    unsigned char type = 0;
    unsigned short function = 0;
    unsigned char high = 0;
    unsigned char low = 0;
    int block = m_block;
    int instance = m_instance;
    CHBMemoryStream reply;
    unsigned address = message.address();
    CMostHeader header(message.m_40);
    unsigned char operation = message.m_40.operation();
    unsigned short length = message.m_40.length();
    CMostFunction *entry;
    do {
        if (operation == 1) {
            if (length != 2) {
                unsigned char error = 5;
                writeChecked(trace, reply, error);
            } else {
                readChecked(trace, header.m_data, high);
                readChecked(trace, header.m_data, low);
                function = low | high << 8;
                int index = m_32.find(function);
                if (index != -1) {
                    entry = m_32[index];
                    if (entry && entry->hasNotification()) {
                        if (!entry->readNotificationGet(address))
                            trace.error(msgGetError);
                    } else {
                        index = -1;
                    }
                }
                if (index != -1)
                    break;
                unsigned char error = 7;
                unsigned char position = 1;
                if (function > 4095)
                    error = 6;
                writeChecked(trace, reply, error);
                writeChecked(trace, reply, position);
                writeChecked(trace, reply, high);
                writeChecked(trace, reply, low);
            }
        } else if (operation == 0) {
            readByte(header.m_data, type);
            if ((length != 5 && isFunctionType(type)) || (length != 3 && isAllType(type))) {
                unsigned char error = 5;
                writeByte(reply, error);
            } else {
                readByte(header.m_data, high);
                readByte(header.m_data, low);
                unsigned short device = low | high << 8;
                if (device != message.m_40.sender()) {
                    unsigned char error = 6;
                    unsigned char position = 2;
                    writeByte(reply, error);
                    writeByte(reply, position);
                    writeByte(reply, high);
                    writeByte(reply, low);
                } else {
                    int receiver = device | message.m_24 << 16;
                    if (isSetOrFunctionType(type) || type == 2) {
                        int active;
                        if (isFunctionType(type)) {
                            int count = readByte(header.m_data, high);
                            count += readByte(header.m_data, low);
                            function = low | high << 8;
                            if (count == 2) {
                                if (function == 3) {
                                    active = type == 1;
                                    goto notify;
                                } else {
                                    unsigned char error = 0x20;
                                    unsigned char position = 0x10;
                                    writeByte(reply, error);
                                    writeByte(reply, position);
                                    writeByte(reply, high);
                                    writeByte(reply, low);
                                }
                            } else {
                                unsigned char error = 5;
                                writeByte(reply, error);
                            }
                        } else {
                            if (isInvalidAllType(type))
                                hbAssertFailed(294, sourceFile);
                            active = type == 0;
                            function = 3;
                        notify:
                            if (active) {
                                entry = m_32.at(m_32.find(function)).m_function;
                                entry->readNotification(type, receiver);
                                trace.info(msgCalled, function, receiver);
                            }
                            break;
                        }
                    } else {
                        unsigned char error = 6;
                        unsigned char position = 1;
                        writeByte(reply, error);
                        writeByte(reply, position);
                        writeByte(reply, type);
                    }
                }
            }
        } else {
            unsigned char error = 4;
            writeByte(reply, error);
            writeByte(reply, operation);
        }
        trace.error(msgNotificationError, address);
        CMostAddress target(address, block, instance, 1, 15, reply.size());
        CMostMessage *answer = createReply(CMostHeader(target, reply, 0, 255));
        answer->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(address >> 16, 0));
    } while (0);
}
