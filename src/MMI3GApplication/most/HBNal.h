#ifndef HBNAL_H
#define HBNAL_H

class CGNalMostConfig;
struct CGNalCallbacks;

class CGNalInputStream {
public:
    virtual void v0();
};

class CGNalOutputStream {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void *data, int size);
    int append(const void *data, int size) { return write(data, size); }
    CGNalOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
};

class CGNalStream : public CGNalInputStream, public CGNalOutputStream {
public:
    void reserve(int size) __asm__("FUN_0807db4c");
    const unsigned char *data() const __asm__("FUN_0807d964");
    int size() const { return m_size; }
    void setSize(int size) { m_size = size; }

private:
    int m_8[2];
    int m_size;
    int m_20;
};

struct CGNalMessage {
    CGNalMessage();
    ~CGNalMessage();

    void setDeviceId(unsigned short deviceId)
    {
        m_deviceId[0] = deviceId >> 8;
        m_deviceId[1] = deviceId;
    }
    void setFblock(unsigned char fblock) { m_fblock = fblock; }
    void setInstance(unsigned char instance) { m_instance = instance; }
    void setOperation(unsigned char operation) { m_operation = operation; }
    void setFunctionId(unsigned short functionId)
    {
        m_functionId[0] = functionId >> 8;
        m_functionId[1] = functionId;
    }
    void setLength(unsigned short length)
    {
        m_length[0] = length >> 8;
        m_length[1] = length;
    }

    int deviceId() const { return m_deviceId[1] | m_deviceId[0] << 8; }
    int functionId() const { return m_functionId[1] | m_functionId[0] << 8; }
    int length() const { return m_length[1] | m_length[0] << 8; }

    unsigned char m_deviceId[2];
    unsigned char m_fblock;
    unsigned char m_instance;
    unsigned char m_functionId[2];
    unsigned char m_operation;
    unsigned char m_length[2];
    CGNalStream m_data;
    int m_type;
    int m_retries;
};

class CGNalNetServices {
public:
    int send(const CGNalMessage &message) __asm__("FUN_093c7d7c");
    int setExclusiveMode(int isExclusive) __asm__("FUN_093c7d4c");
    int deleteAll() __asm__("FUN_093c7b10");
};

class CGNalMutex {
public:
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

int netServiceInit(void *listener, const CGNalCallbacks *callbacks, int flags, CGNalMostConfig *config)
    __asm__("FUN_09370a70");
int netServiceRun() __asm__("FUN_09370cd0");
int netServiceSendMessage(const CGNalMessage &message) __asm__("FUN_09370fd4");
int netServiceSetInstance(unsigned short deviceId, unsigned char instance) __asm__("FUN_093712fc");
int netServiceChangeFBlock(unsigned short deviceId, unsigned char fblock, unsigned char instance, unsigned char newInstance)
    __asm__("FUN_09371384");
void netServiceStartTimer(unsigned delay, unsigned period) __asm__("FUN_0937163c");
void netServiceStartMhpTxDelayTimer(unsigned delay) __asm__("FUN_09371748");
int netServiceSetExclusiveMode(int isExclusive) __asm__("FUN_093719f8");

#endif
