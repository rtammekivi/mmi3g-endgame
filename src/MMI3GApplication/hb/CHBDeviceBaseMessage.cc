/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN11CMostHeaderC1ERKS_=0x0808cd84 _ZN11CMostHeaderC1ERK12CMostAddressRK15CHBMemoryStreamii=0x0808cd48 _ZN11CMostHeaderD1Ev=0x0808cdc0 _ZN12CMostAddressC1Etiiiit=0x0808d18c _ZN12CMostAddressD1Ev=0x0808d21c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c */
#include "CHBTrace.h"

#pragma interface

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

    void rewind() { m_20 = 0; }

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

    unsigned short function() const { return m_5 | m_4 << 8; }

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
    int m_36;
    int m_kind;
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
    virtual int process(const CMostHeader &data, unsigned address);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int handles(unsigned short function);

    int m_4[33];
    int m_timeout;
};

unsigned short functionId(const CMostFunction *function) __asm__("FUN_0808e864");

struct CMostFunctionEntry {
    unsigned short m_key;
    CMostFunction *m_function;
};

class CMostFunctionMap {
public:
    int count() const { return m_0; }

    int find(const unsigned short &key) const __asm__("FUN_0808ffc0");
    int remove(const unsigned short &key) __asm__("FUN_08090004");
    const CMostFunctionEntry &at(int index) const __asm__("FUN_0808ee64");

private:
    int m_0;
    int m_4[6];
};

class CHBDeviceBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void activate();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void readNotification(const CMostMessage &message);

    void processMOSTMessage(const CMostMessage &message) __asm__("FUN_08091a54");
    void replyFunctionIds(const CMostMessage &message) __asm__("FUN_08090634");

    int isRegistered() const { return m_state == 2; }

private:
    void replyFunctions(const CMostMessage &message) __asm__("FUN_08091630");
    void replyVersion(const CMostMessage &message) __asm__("FUN_080903cc");

    unsigned char m_block;
    unsigned char m_instance;
    int m_8[6];
    CMostFunctionMap m_functions;
    int m_60[22];
    int m_state;
    int m_hidesBlockFunctions;
    int m_156;
    int m_activatesOnMessage;
    int m_isActivated;
    int m_hasVersion;
    int m_172[2];
    int m_timeout;
};

extern const char msgWriteError[] __asm__("s_093d7564");
extern const char msgReadError[] __asm__("s_093d7584");

extern const CHBTraceInfo processInfo __asm__("d_09a6b838");
extern const char sourceFile[] __asm__("s_093d753c");
extern const char msgProcess[] __asm__("s_093d762c");
extern const char msgProcessFailed[] __asm__("s_093d7650");
extern const unsigned short functionIdsKey __asm__("d_093d7500");

extern const CHBTraceInfo functionIdsInfo __asm__("d_09a6b82c");

int readByte(CHBInputStream *stream, unsigned char &value) __asm__("FUN_0805e960");
int writeByte(CHBOutputStream *stream, const unsigned char &value) __asm__("FUN_0805e97e");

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

void CHBDeviceBase::replyFunctionIds(const CMostMessage &message)
{
    CHBTrace trace(&functionIdsInfo);
    unsigned char high = 0;
    unsigned char low = 0;
    int block = m_block;
    int instance = m_instance;
    CHBMemoryStream reply;
    unsigned address = message.address();
    CMostHeader header(message.m_40);
    unsigned char operation = message.m_40.operation();
    int replyOperation = 12;
    unsigned short length = message.m_40.length();
    if (operation == 1) {
        if (length != 2) {
            unsigned char error = 5;
            writeChecked(trace, reply, error);
            replyOperation = 15;
        } else {
            readChecked(trace, const_cast<CMostHeader &>(message.m_40).m_data, high);
            readChecked(trace, const_cast<CMostHeader &>(message.m_40).m_data, low);
            unsigned short function = low | high << 8;
            writeByte(&reply, high);
            writeByte(&reply, low);
            for (int i = 0; i < m_functions.count(); i++) {
                CMostFunction *entry = m_functions.at(i).m_function;
                if (entry->handles(function)) {
                    unsigned char idLow = functionId(entry);
                    unsigned char idHigh = functionId(entry) >> 8;
                    writeByte(&reply, idHigh);
                    writeByte(&reply, idLow);
                }
            }
        }
    } else {
        replyOperation = 15;
        switch (operation) {
        case 6:
        case 7:
        case 8: {
            replyOperation = 9;
            unsigned char senderHigh = 0xff;
            unsigned char senderLow = 0xff;
            CHBMemoryStream &data = const_cast<CMostHeader &>(message.m_40).m_data;
            data.rewind();
            readByte(&data, senderHigh);
            readByte(&data, senderLow);
            writeByte(&reply, senderHigh);
            writeByte(&reply, senderLow);
            break;
        }
        }
        unsigned char error = 4;
        writeChecked(trace, reply, error);
        writeChecked(trace, reply, operation);
    }
    length = reply.size();
    CMostAddress target(address, block, instance, 2, replyOperation, length);
    CMostMessage *answer = createReply(CMostHeader(target, reply, 0, 255));
    answer->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(address >> 16, 0));
}

static inline int isReply(int kind)
{
    return kind == 2 || kind == 4;
}

static inline int isBroadcast(int kind)
{
    return kind == 3 || kind == 17;
}

void CHBDeviceBase::processMOSTMessage(const CMostMessage &message)
{
    CHBTrace trace(&processInfo);
    if (m_activatesOnMessage && !isRegistered()) {
        activate();
        m_isActivated = 1;
    }
    unsigned short function = message.m_40.function();
    trace.info(msgProcess, function);
    if (function == 0) {
        if (m_functions.find(functionIdsKey) != -1) {
            hbAssertFailed(197, sourceFile);
            m_functions.remove(functionIdsKey);
        }
        replyFunctions(message);
    } else if (function == 1 && !m_hidesBlockFunctions) {
        readNotification(message);
    } else if (function == 2 && !m_hidesBlockFunctions) {
        replyFunctionIds(message);
    } else if (function == 16 && m_hasVersion) {
        replyVersion(message);
    } else {
        const CMostHeader &data = message.m_40;
        unsigned address = message.address();
        int index = m_functions.find(function);
        if (index != -1) {
            CMostFunction *entry = m_functions.at(index).m_function;
            if (entry) {
                entry->m_timeout = m_timeout;
                if (!entry->process(data, address))
                    trace.warning(msgProcessFailed, function);
            }
        } else if (!isReply(data.m_kind) && !isBroadcast(data.m_kind)) {
            int block = m_block;
            int instance = m_instance;
            unsigned char error = 3;
            CHBMemoryStream reply;
            writeChecked(trace, reply, error);
            CMostAddress target(address, block, instance, function, 15, reply.size());
            CMostMessage *answer = createReply(CMostHeader(target, reply, 0, 255));
            answer->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(address >> 16, 0));
        }
    }
}
