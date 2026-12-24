#ifndef HBNALSYS_H
#define HBNALSYS_H

struct CGNalBuffer;

unsigned char *nalBufferData(CGNalBuffer *buffer) __asm__("FUN_093bc24c");
unsigned short nalBufferLength(CGNalBuffer *buffer) __asm__("FUN_093bc262");
CGNalBuffer *nalAllocateRxBuffer(unsigned short length) __asm__("FUN_093b6f80");
void nalRxCompleted(CGNalBuffer *buffer) __asm__("FUN_093b7160");
void nalTxCompleted(CGNalBuffer *buffer) __asm__("FUN_093b7110");

class CGNalMostConfig {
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
    virtual int boundary();
    virtual int nodeAddress();
};

struct CGNalConfig {
    int m_isMostUsed;
    int m_isResetUsed;
    const char *m_controlDevice;
    const char *m_dataDevice;
    const char *m_filterLibrary;
    int m_isI2cUsed;
    int m_24;
};

struct CGNalI2cMessage {
    unsigned m_address;
    unsigned m_format;
    int m_length;
    unsigned m_stop;
    unsigned char m_data[1000];
} __attribute__((packed));

class CGNalI2cDevice {
public:
    int control(unsigned command, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
};

int nalSysInit(CGNalMostConfig *config) __asm__("FUN_0937216c");
int nalSysDeinit() __asm__("FUN_09372384");
void nalSysAttachI2cInterrupt(const void *event) __asm__("FUN_093723f0");
int nalSysOnInitialized() __asm__("FUN_093724f8");
void nalSysLldReset() __asm__("FUN_09372660");
int nalSysLldTransmitI2c(CGNalBuffer *buffer, const unsigned char *data, int length) __asm__("FUN_09372788");
int nalSysLldHandleRxMessage(const unsigned char *message, const char *name) __asm__("FUN_0937296c");
int nalSysLldI2cReceived() __asm__("FUN_09372aa0");
unsigned char nalSysLldSendMlbMessage(CGNalBuffer *buffer, const unsigned char *data, int length)
    __asm__("FUN_09372d60");

#endif
