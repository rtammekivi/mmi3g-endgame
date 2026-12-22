#ifndef CGGENERALLOGDEVCTRL_H
#define CGGENERALLOGDEVCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBLogFuncBase.h"

extern const CHBTraceInfo traceLogDevCtrl __asm__("d_09cdc24c");
extern const char sourceFileLogDevCtrl[] __asm__("s_09519ca4");

enum {
    FUNCTION_DTCP_START_PROCESS = 0x120,
    FUNCTION_DTCP_STATUS = 0x123,
    FUNCTION_DTCP_CONTENT_KEY_PROCESS = 0x125
};

enum {
    ERROR_DTCP_FUNCTION_SPECIFIC = 0x20,
    ERROR_DTCP_BUSY = 0x43
};

enum {
    TIMER_DTCP_START,
    TIMER_DTCP_START_RESULT
};

struct CLogDevEvent {
    int m_0[5];
    int m_reason;
    unsigned short m_fblockKey;
    unsigned short m_functionId;
};


class CLogDevEventClient {
public:
    CLogDevEventClient();
    virtual ~CLogDevEventClient();
    virtual void processEvent(CLogDevEvent *event);
    virtual int isAvailable();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

private:
    int m_4[3];
};

class CLogDevTimerListener {
public:
    virtual void onTimeout(int id);
};

class CDTCPProcedure : public CHBLogFuncBase {
public:
    CDTCPProcedure(CHBLogFuncConfig *config);
    virtual ~CDTCPProcedure();

    int isErrorReceived() __asm__("FUN_0843cf3c");
    CHBMessageStream errorData() __asm__("FUN_08409f90");
    unsigned char errorCode() { return rawErrorCode(); }
    int rawErrorCode() __asm__("FUN_080b40c0");
    void clearError() __asm__("FUN_0836dbf4");
    void setNotificationTimeout(unsigned ms) __asm__("FUN_0843cf4c");
    void setBusyTimeout(unsigned ms) __asm__("FUN_0843cf80");
    void setRetryTimeout(unsigned ms) __asm__("FUN_0843cfb4");
};

class CDTCPStartProcedure : public CDTCPProcedure {
public:
    CDTCPStartProcedure(CHBLogFuncConfig *config);
    virtual ~CDTCPStartProcedure();

    int setSourceFBlock(unsigned char fblock) __asm__("FUN_0843cfe8");
    int setSourceInstance(unsigned char instance) __asm__("FUN_0843d040");
    int startResult() __asm__("FUN_0843eb7c");
};

class CDTCPContentKeyProcedure : public CDTCPProcedure {
public:
    CDTCPContentKeyProcedure(CHBLogFuncConfig *config);
    virtual ~CDTCPContentKeyProcedure();

    int setSourceFBlock(unsigned char fblock) __asm__("FUN_0843d098");
    int setSourceInstance(unsigned char instance) __asm__("FUN_0843d0f0");
    int setSourcePlug(unsigned char plug) __asm__("FUN_0843d148");
    int setSinkPlug(unsigned char plug) __asm__("FUN_0843d1a0");
    int setPacketFormat(int format) __asm__("FUN_0843d1f8");
    int setMediaType(unsigned char type) __asm__("FUN_0843d250");
    int setPacketLength(unsigned short length) __asm__("FUN_0843d2a8");
    int setFrameSize(unsigned short size) __asm__("FUN_0843d300");
    int startResult() __asm__("FUN_0843efe0");
};

class CDTCPLogDev : public CHBLogDevBase {
public:
    CDTCPLogDev(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    virtual ~CDTCPLogDev();

    CDTCPStartProcedure *startProcedure() __asm__("FUN_0843f370");
    CDTCPContentKeyProcedure *contentKeyProcedure() __asm__("FUN_0843f382");
    CDTCPProcedure *statusProperty() __asm__("FUN_0843f396");
};

class CLogDevTimerManager {
public:
    CLogDevTimerManager(CLogDevTimerListener *listener);
    ~CLogDevTimerManager();
    void startTimer(int id, int interval) __asm__("FUN_084403c4");
    void stopTimer(int id) __asm__("FUN_084406ec");

private:
    int m_0[16];
};

struct CDTCPStartRequest {
    unsigned char m_sourceFBlock;
    unsigned char m_sourceInstance;

    unsigned short source() const { return m_sourceFBlock << 8 | m_sourceInstance; }
};

struct CDTCPContentKeyRequest {
    CDTCPContentKeyRequest(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug, unsigned char sinkPlug);

    unsigned char m_sourceFBlock;
    unsigned char m_sourceInstance;
    unsigned char m_sourcePlug;
    unsigned char m_sinkPlug;
};

enum DTCPResult {
    DTCP_RESULT_FAILED,
    DTCP_RESULT_SUCCESS,
    DTCP_RESULT_BUSY
};

class CDTCPLogDevListener {
public:
    virtual void connected(unsigned short sink);
    virtual void disconnected(unsigned short sink);
    virtual void startProcedureResult(unsigned short sink, unsigned short source, int result);
    virtual void vf0c();
    virtual void vf10();
    virtual void startProcedureRequested(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sinkFBlock,
        unsigned char sinkInstance);
    virtual void vf18();
    virtual void vf1c();
    virtual void startProcedureError(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sinkFBlock,
        unsigned char sinkInstance, unsigned char code, const CHBMessageStream &data);
    virtual void contentKeyRequested(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug,
        unsigned char sinkFBlock, unsigned char sinkInstance, unsigned char sinkPlug);
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
};

class CGGeneralLogDevCtrl : public CLogDevEventClient, public CLogDevTimerListener {
public:
    CGGeneralLogDevCtrl(unsigned short fblockKey, CDTCPLogDevListener *listener, int retryInterval, unsigned maxRetries, int timeout);
    virtual ~CGGeneralLogDevCtrl();
    virtual void processEvent(CLogDevEvent *event);

    CGGeneralLogDevCtrl *self() __asm__("FUN_0843d390") __attribute__((const));
    int isConnected() __asm__("FUN_0843d9c0");
    int isStartPending() __asm__("FUN_0843d3a0");
    int nodeId() __asm__("FUN_0843d9de");
    int sendStartProcedure(unsigned char sourceFBlock, unsigned char sourceInstance) __asm__("FUN_0843d6cc");
    int abortStartProcedure() __asm__("FUN_0843d78c");
    int contentKeyGranted() __asm__("FUN_0843d900");
    int raiseStartProcedure(unsigned char sourceFBlock, unsigned char sourceInstance) __asm__("FUN_0843d3b8");
    int raiseContentKeyProcedure(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug,
        unsigned char sinkPlug, int packetFormat, unsigned char mediaType, unsigned short packetLength, unsigned short frameSize)
        __asm__("FUN_0843d514");
    int sendContentKeyProcedure(unsigned char sourceFBlock, unsigned char sourceInstance, unsigned char sourcePlug,
        unsigned char sinkPlug, int packetFormat, unsigned char mediaType, unsigned short packetLength, unsigned short frameSize)
        __asm__("FUN_0843d804");
    void processStatus(CLogDevEvent *event) __asm__("FUN_0843db1c");
    void processStartResult(CLogDevEvent *event) __asm__("FUN_0843dcb4");
    void processContentKeyResult(CLogDevEvent *event) __asm__("FUN_0843dbc4");
    void processStartProcessing() __asm__("FUN_0843ddf4");
    void processContentKeyProcessing() __asm__("FUN_0843df00");
    void processStartError(CLogDevEvent *event) __asm__("FUN_0843e12c");
    void processContentKeyError(CLogDevEvent *event) __asm__("FUN_0843dff0");

private:
    unsigned char sinkFBlock() const { return m_fblockKey >> 8; }
    unsigned char sinkInstance() const { return m_fblockKey; }

    unsigned short m_fblockKey;
    CDTCPLogDev *m_logDev;
    unsigned m_maxRetries;
    int m_retryInterval;
    int m_timeout;
    unsigned m_retries;
    CDTCPStartRequest *m_startRequest;
    CDTCPContentKeyRequest *m_contentKeyRequest;
    CDTCPStartProcedure *m_startProcedure;
    CDTCPContentKeyProcedure *m_contentKeyProcedure;
    CDTCPProcedure *m_status;
    CDTCPLogDevListener *m_listener;
    CLogDevTimerManager m_timers;
};

CDTCPLogDev *createLogDev(unsigned short fblockKey, CLogDevEventClient *client, int parameter) __asm__("FUN_0843e5b0");

#endif
