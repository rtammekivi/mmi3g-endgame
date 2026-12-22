#ifndef CGDSPSINKDTCPEXCHANGE_H
#define CGDSPSINKDTCPEXCHANGE_H

#pragma interface

#include "CHBTrace.h"
#include "CGMmeDSPMessage.h"
#include "CGMmeDSPCommunicationIPC.h"
#include "CGMmeMostDevConfig.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern "C" {
void *memset(void *to, int value, unsigned size);
char *strcat(char *to, const char *from);
int sprintf(char *to, const char *format, ...);
}

class CDTCPInputStream {
public:
    int readByte(unsigned char &value) __asm__("FUN_0805e960");
    virtual ~CDTCPInputStream();
};

class CDTCPOutputStream {
public:
    int writeByte(const unsigned char &value) __asm__("FUN_0805e97e");
    virtual ~CDTCPOutputStream();
    virtual int capacity();
    virtual int free();
    virtual int flush();
    virtual int write(const void *data, int size);
};

class CDTCPBuffer : public CDTCPInputStream, public CDTCPOutputStream {
public:
    CDTCPBuffer();
    CDTCPBuffer(int capacity);
    CDTCPBuffer(const CDTCPBuffer &other);
    ~CDTCPBuffer();
    const unsigned char *data() const __asm__("FUN_0807d964");
    void append(const CDTCPBuffer &other, unsigned size) __asm__("FUN_0807db64");
    unsigned size() const { return m_size; }

private:
    int m_8[2];
    unsigned m_size;
    int m_20;
};

enum EDTCPOpType {
    DTCP_START_RESULT = 2,
    DTCP_GET = 1,
    DTCP_RESULT = 12,
    DTCP_ERROR = 15
};

enum EDTCPFunction {
    DTCP_CONTROL_PACKET = 0x121,
    DTCP_STATUS = 0x122,
    DTCP_CIPHER_STATUS = 0x123,
    DTCP_INFO = 0x124
};

class CDTCPSourceProperty {
public:
    virtual ~CDTCPSourceProperty();
    virtual void cancel();
    void setReceiver(int address) __asm__("FUN_08099c64");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorInfo(int info) __asm__("FUN_08099b90");
    void setErrorData(const CDTCPBuffer &data) __asm__("FUN_08099bc4");
    int sendError() __asm__("FUN_08099b1a");
    int sendMessage(int opType) __asm__("FUN_080ac1f0");

    void registerClient(void *client) __asm__("FUN_0809a75c");
};

class CDTCPSourceControlPacket : public CDTCPSourceProperty {
public:
    int setFblockId(unsigned char id) __asm__("FUN_09005254");
    int setInstanceId(unsigned char id) __asm__("FUN_090052ac");
    int setPacket(const CDTCPBuffer &packet) __asm__("FUN_09005304");
    unsigned char fblockId() __asm__("FUN_09005200");
    unsigned char instanceId() __asm__("FUN_0900521c");
    const CDTCPBuffer &packet() __asm__("FUN_09005238");
};

class CDTCPSourceStatus : public CDTCPSourceProperty {
public:
    int setFblockId(unsigned char id) __asm__("FUN_090056cc");
    int setInstanceId(unsigned char id) __asm__("FUN_09005724");
    int setPacket(const CDTCPBuffer &packet) __asm__("FUN_0900577c");
    unsigned char fblockId() __asm__("FUN_09005678");
    unsigned char instanceId() __asm__("FUN_09005694");
    const CDTCPBuffer &packet() __asm__("FUN_090056b0");
};

class CDTCPSourceCipherStatus : public CDTCPSourceProperty {
public:
    int setSinkNumber(unsigned char number) __asm__("FUN_09005a20");
    int setState(int state) __asm__("FUN_09005a78");
    int setKey(unsigned char key) __asm__("FUN_09005ad4");
    int setCipherError(int error) __asm__("FUN_09005b2c");
    int sendStatus(int opType) __asm__("FUN_0809eb84");
};

class CDTCPSourceSyncDataInfo : public CDTCPSourceProperty {
public:
    int setSourceCount(unsigned char count) __asm__("FUN_09004ac4");
    int setSinkCount(unsigned char count) __asm__("FUN_09004b1c");
};

class CDTCPSourceFblock {
public:
    void registerClient(void *client) __asm__("FUN_0808eec8");
    void unregisterClient(void *client) __asm__("FUN_0808fecc");
    void unregisterNotification(void *client) __asm__("FUN_0808ee78");
    unsigned short key() const { return (m_fblockId << 8) | m_instanceId; }
    unsigned char fblockId() const { return m_fblockId; }
    unsigned char instanceId() const { return m_instanceId; }

    char m_0[4];
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    char m_6[178];
    CDTCPSourceProperty m_notification;
    char m_188[444];
    CDTCPSourceProperty m_sourceInfo;
    char m_636[468];
    CDTCPSourceProperty m_allocate;
    char m_1108[3952];
    CDTCPSourceSyncDataInfo m_syncDataInfo;
    char m_5064[780];
    CDTCPSourceControlPacket m_controlPacket;
    char m_5848[516];
    CDTCPSourceStatus m_status;
    char m_6368[516];
    CDTCPSourceCipherStatus m_cipherStatus;
    char m_6888[516];
};

class CDTCPSinkByte {
public:
    int get() __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CDTCPSinkRaw {
public:
    const CDTCPBuffer &get() __asm__("FUN_0809baa4");

private:
    int m_0[17];
};

class CDTCPErrorInfo {
public:
    virtual ~CDTCPErrorInfo();
};

class CDTCPSinkFunction {
public:
    int request(int opType) __asm__("FUN_08c65774");
    int errorCode() __asm__("FUN_080b40c0");
    CDTCPBuffer errorInfo() __asm__("FUN_08409f90");
    unsigned char fblockId() { return m_fblockId.get(); }
    unsigned char instanceId() { return m_instanceId.get(); }

    char m_0[480];
    CDTCPSinkRaw m_packet;
    CDTCPSinkByte m_fblockId;
    CDTCPSinkByte m_instanceId;
};

class CDTCPSinkControlPacket : public CDTCPSinkFunction {
public:
    int setFblockId(unsigned char id) __asm__("FUN_0873c878");
    int setInstanceId(unsigned char id) __asm__("FUN_0873c8d0");
    int setPacket(const CDTCPBuffer &packet) __asm__("FUN_0873c928");
    int validate() __asm__("FUN_08fe49f0");
};

class CDTCPSinkStatus : public CDTCPSinkFunction {
public:
    int setFblockId(unsigned char id) __asm__("FUN_0873c980");
    int setInstanceId(unsigned char id) __asm__("FUN_0873c9d8");
    int setPacket(const CDTCPBuffer &packet) __asm__("FUN_0873ca30");
    int validate() __asm__("FUN_08fe4dd0");
};

class CDTCPSinkCipherStatus {
public:
    int setSinkNumber(unsigned char number) __asm__("FUN_0873ca88");
    int validate() __asm__("FUN_08fe50c4");
    int request(int opType) __asm__("FUN_08c5ae20");
};

class CHBLogDevHandler;

class CDTCPSinkLogDev {
public:
    static CDTCPSinkLogDev *create(unsigned short address, CHBLogDevHandler *handler, int flags)
        __asm__("FUN_0873d988");
    void removeFunctionHandler(CHBLogDevHandler *handler) __asm__("FUN_08c6f160");
    void detach(CHBLogDevHandler *handler) __asm__("FUN_08c6f068");
    void attach(CHBLogDevHandler *handler) __asm__("FUN_08c6f1bc");
    CDTCPSinkControlPacket &controlPacket() __asm__("FUN_08fe595c");
    CDTCPSinkStatus &status() __asm__("FUN_08fe5970");
    CDTCPSinkCipherStatus &cipherStatus() __asm__("FUN_08fe5984");

    unsigned short key() const { return (m_fblockId << 8) | m_instanceId; }

    char m_0[4];
    unsigned char m_fblockId;
    char m_5[59];
    unsigned char m_instanceId;
};

class CDTCPTimerListener;

class CDTCPTimer {
public:
    CDTCPTimer(CDTCPTimerListener *listener);
    ~CDTCPTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int operator==(int id) const __asm__("FUN_080949b0");
    int isRunning() const { return m_handle != 0; }

private:
    int m_0[3];
    int m_handle;
};

struct SDTCPSinkNotification {
    int m_reason;
    unsigned short m_address;
    unsigned short m_functionId;
    int m_8[2];
    int m_routingAddress;
};

struct CDTCPSinkEvent {
    int m_0[5];
    SDTCPSinkNotification m_notification;
};

struct CDTCPTimerEvent {
    int m_0[5];
    int m_id;
};

struct CDSPMessageNotification {
    int m_0[5];
    CGMmeDSPMessage m_message;
};

struct CDSPWorkerReady;

class CDSPMessageHandler {
public:
    CDSPMessageHandler();
    virtual ~CDSPMessageHandler();
    virtual void processMessage(const CDSPMessageNotification &event);

private:
    int m_4[3];
};

class CDSPWorkerStateHandler {
public:
    CDSPWorkerStateHandler();
    virtual ~CDSPWorkerStateHandler();
    virtual void processWorkerReady(const CDSPWorkerReady &event);

private:
    int m_4[3];
};

class CDTCPDeviceInfoHandler {
public:
    CDTCPDeviceInfoHandler();
    virtual ~CDTCPDeviceInfoHandler();
    virtual void processDeviceInfoEvent(const CDTCPSinkEvent &event);

private:
    int m_4[3];
};

class CHBLogDevHandler {
public:
    CHBLogDevHandler();
    virtual ~CHBLogDevHandler();
    virtual void processLogDevInfoEvent(const CDTCPSinkEvent &event);

private:
    int m_4[3];
};

class CDTCPTimerListener {
public:
    CDTCPTimerListener();
    virtual ~CDTCPTimerListener();
    virtual void processTimerEvent(const CDTCPTimerEvent &event);

private:
    int m_4[3];
};

class CGDSPSinkDTCPExchange : public CDSPMessageHandler,
                              public CDSPWorkerStateHandler,
                              public CDTCPDeviceInfoHandler,
                              public CHBLogDevHandler,
                              public CDTCPTimerListener {
public:
    CGDSPSinkDTCPExchange(void *owner, CDTCPSourceFblock *source, const CGMmeMostDevConfig *config);
    virtual ~CGDSPSinkDTCPExchange();
    virtual void processMessage(const CDSPMessageNotification &event) __asm__("FUN_08fe75e4");
    virtual void processWorkerReady(const CDSPWorkerReady &event) __asm__("FUN_08fe6740");
    virtual void processDeviceInfoEvent(const CDTCPSinkEvent &event) __asm__("FUN_08fe8b44");
    virtual void processLogDevInfoEvent(const CDTCPSinkEvent &event) __asm__("FUN_08fe8c68");
    virtual void processTimerEvent(const CDTCPTimerEvent &event) __asm__("FUN_08fe7fd4");
    void sendMessage(const CGMmeDSPMessage &message) __asm__("FUN_08fe7c9c");

private:
    void processDSPMessage(const CGMmeDSPMessage &message) __asm__("FUN_08fe7534");
    void processControlPacket(const CGMmeDSPMessage &message) __asm__("FUN_08fe6e04");
    void processStatus(const CGMmeDSPMessage &message) __asm__("FUN_08fe71f0");
    void processCipherStatus(const CGMmeDSPMessage &message) __asm__("FUN_08fe7494");
    void onControlPacketStartResult(const CGMmeDSPMessage &message) __asm__("FUN_08fe69b0");
    void onControlPacketError(const CGMmeDSPMessage &message) __asm__("FUN_08fe6b5c");
    void onControlPacketResult(const CGMmeDSPMessage &message) __asm__("FUN_08fe6c68");
    void onStatusStartResult(const CGMmeDSPMessage &message) __asm__("FUN_08fe6eb8");
    void onStatusError(const CGMmeDSPMessage &message) __asm__("FUN_08fe6868");
    void onStatusResult(const CGMmeDSPMessage &message) __asm__("FUN_08fe7054");
    void onCipherStatusGet(const CGMmeDSPMessage &message) __asm__("FUN_08fe7290");
    void onCipherStatusError(const CGMmeDSPMessage &message) __asm__("FUN_08fe690c");
    void onCipherStatusStatus(const CGMmeDSPMessage &message) __asm__("FUN_08fe7374");
    void updateFromControlPacketResult(CGMmeDSPMessage &message) __asm__("FUN_08fe7754");
    void updateFromControlPacketError(CGMmeDSPMessage &message) __asm__("FUN_08fe78dc");
    void updateFromStatusResult(CGMmeDSPMessage &message) __asm__("FUN_08fe7a00");
    void updateFromStatusError(CGMmeDSPMessage &message) __asm__("FUN_08fe7b78");
    void processSinkResponse(const SDTCPSinkNotification &notification) __asm__("FUN_08fe7de0");
    void processSinkRequest(const SDTCPSinkNotification &notification) __asm__("FUN_08fe870c");
    CDTCPSinkLogDev *attachSink(unsigned short address) __asm__("FUN_08fe8678");
    static void setPayload(CGMmeDSPMessage &message, const CDTCPBuffer &data) __asm__("FUN_08fe664c");
    static void unsubscribe(CGDSPSinkDTCPExchange *exchange) __asm__("FUN_08fe6718");
    static CDTCPBuffer payload(const CGMmeDSPMessage &message) __asm__("FUN_08fe667c");
    static const char *packetType(unsigned char type) __asm__("FUN_08fe6790");
    static const char *subFunction(unsigned char function) __asm__("FUN_08fe67c8");

    void *m_owner;
    CDTCPSourceFblock *m_source;
    CDTCPSinkLogDev *m_sink;
    const CGMmeMostDevConfig *m_config;
    CGMmeDSPCommunicationIPC m_ipc;
    int m_isOpen;
    unsigned short m_thread;
    CDTCPTimer m_timer;
    int m_routingAddress;
};

#endif
