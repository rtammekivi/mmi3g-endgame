/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16CMostFunctionMapC1Ev=0x0808f360 _ZN16CMostFunctionMapD1Ev=0x0808f138 _ZN19CMostFunctionIdListC1Ei=0x0806b5d4 _ZN19CMostFunctionIdListD1Ev=0x080624a4 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const unsigned short functionIdsKey __asm__("d_095e4fd0");
extern const unsigned short notificationKey __asm__("d_095e4fce");
extern const unsigned char invalidOperation __asm__("d_095e4fcd");
extern const unsigned char invalidLength __asm__("d_095e4fcc");

int hbThreadId() __asm__("FUN_08083014");

class CHBOutputStream {
private:
    int m_0;
};

class CHBInputStream {
private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    int size() const { return m_16; }
    void clear() { m_16 = 0; }
    void reserve(int size) __asm__("FUN_0807db4c");

private:
    int m_8[2];
    int m_16;
    int m_20;
};

CHBOutputStream *writeByte(CHBOutputStream *stream, const unsigned char &value) __asm__("FUN_0805e97e");

class CHBQueueAddress {
public:
    CHBQueueAddress(unsigned short queue, int process);
    ~CHBQueueAddress() {}

private:
    int m_0[2];
};

class CHBThreadAddress {
public:
    CHBThreadAddress(int thread, int process);
    ~CHBThreadAddress() {}

private:
    int m_0[2];
};

struct CMostHeader {
    void setLength(unsigned short length)
    {
        unsigned char *bytes = &m_lengthHigh;
        bytes[0] = length >> 8;
        bytes[1] = length;
    }
    unsigned char operation() const { return m_operation; }
    void setInstance(unsigned char instance) { m_0[3] = instance; }

    unsigned char m_0[6];
    unsigned char m_operation;
    unsigned char m_lengthHigh;
    unsigned char m_lengthLow;
    CHBMemoryStream m_data;
    int m_36;
};

class CMostMessage {
public:
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");
    unsigned short length() const { return m_40.m_lengthLow | m_40.m_lengthHigh << 8; }
    CMostHeader &header() { return m_40; }
    CHBMemoryStream *data() { return &m_40.m_data; }

    int m_0[6];
    unsigned short m_24;
    int m_28[3];
    CMostHeader m_40;
};

CMostMessage *createReply(const CMostHeader &header) __asm__("FUN_08065548");

class CMostFunction;

struct CMostFunctionEntry {
    unsigned short m_key;
    CMostFunction *m_function;
};

class CMostFunctionMap {
public:
    CMostFunctionMap();
    ~CMostFunctionMap();
    CMostFunctionMap &operator=(const CMostFunctionMap &other) __asm__("FUN_08091600");
    int count() const { return m_0; }
    int find(const unsigned short &key) const __asm__("FUN_0808ffc0");
    int insert(const unsigned short &key, CMostFunction *const &function) __asm__("FUN_080914c4");
    const CMostFunctionEntry &operator[](int index) const __asm__("FUN_0808ef18");

private:
    int m_0;
    int m_4[6];
};

class CMostFunctionIdList {
public:
    CMostFunctionIdList(int size);
    ~CMostFunctionIdList();
    int count() const { return m_0; }
    void append(const unsigned short &id) __asm__("FUN_08064768");
    const unsigned short &operator[](int index) const __asm__("FUN_0806b67c");

private:
    int m_0;
    int m_4[3];
};

class CHBDeviceSWDownloadEx {
public:
    void replyFunctions(const CMostMessage &message) __asm__("FUN_087679b4");

private:
    int m_0;
    unsigned char m_4;
    unsigned char m_instance;
    int m_8[6];
    CMostFunctionMap m_32;
};

void CHBDeviceSWDownloadEx::replyFunctions(const CMostMessage &message)
{
    bool isGet = message.m_40.m_operation == 1;
    bool isEmpty = message.length() == 0 && message.m_40.m_data.size() == 0;
    CMostMessage *reply = createReply(message.m_40);
    reply->header().m_36 = 0;
    CHBMemoryStream *data = reply->data();
    data->clear();
    if (isGet && isEmpty) {
        int i = 0;
        int last = 0;
        CMostFunctionMap functions;
        functions = m_32;
        if (functions.find(functionIdsKey) == -1)
            functions.insert(functionIdsKey, 0);
        if (functions.find(notificationKey) == -1)
            functions.insert(notificationKey, 0);
        CMostFunctionIdList ids(functions.count() * 2);
        for (; i < functions.count(); i++) {
            int id = functions[i].m_key;
            bool hidden = id == 2 || id == 256;
            if (!hidden && id != 272) {
                if (functions[i].m_key == last + 1) {
                    last = functions[i].m_key;
                } else {
                    ids.append(last + 1);
                    ids.append(functions[i].m_key);
                    last = functions[i].m_key;
                }
            }
        }
        if (last != 4095)
            ids.append(last + 1);
        unsigned char rest = 0;
        int aligned = 1;
        data->reserve(ids.count() * 2);
        for (i = 0; i < ids.count(); i++) {
            if (aligned) {
                writeByte(reply->data(), ids[i] >> 4);
                rest = ids[i] << 4;
                aligned = 0;
            } else {
                writeByte(reply->data(), rest | (ids[i] >> 8 & 15));
                writeByte(reply->data(), ids[i]);
                aligned = 1;
            }
        }
        if (!aligned)
            writeByte(reply->data(), rest);
        reply->m_40.m_operation = 12;
        unsigned short length = reply->m_40.m_data.size();
        reply->m_40.m_lengthHigh = length >> 8;
        reply->m_40.m_lengthLow = length;
    } else if (!isGet) {
        reply->m_40.setLength(2);
        writeByte(writeByte(data, invalidOperation), reply->m_40.operation());
        reply->m_40.m_operation = 15;
    } else if (!isEmpty) {
        reply->m_40.m_operation = 15;
        reply->m_40.setLength(1);
        writeByte(data, invalidLength);
    }
    reply->m_40.setInstance(m_instance);
    reply->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(message.m_24, 0));
}
