#ifndef CHBLOGFUNCBASE_H
#define CHBLOGFUNCBASE_H

#pragma interface
#include "CHBParameter.h"
#include "MOSTMessage.h"

enum {
    OPTYPE_SET = 0,
    OPTYPE_GET = 1,
    OPTYPE_SETGET = 2,
    OPTYPE_INC = 3,
    OPTYPE_DEC = 4,
    OPTYPE_STATUS = 12,
    OPTYPE_ERRORACK = 14,
    OPTYPE_ERROR = 15
};

enum {
    ERROR_INVALID_LENGTH = 5,
    ERROR_WRONG_PARAMETER = 6,
    ERROR_OPTYPE_NOT_AVAILABLE = 4,
    ERROR_FUNCTION_SPECIFIC = 32
};

enum {
    SUPPORTS_SET = 1,
    SUPPORTS_GET = 2,
    SUPPORTS_SETGET = 4,
    SUPPORTS_INC = 8,
    SUPPORTS_DEC = 16,
    SUPPORTS_STATUS = 0x1000
};

class CHBMessageStream : public CHBStream {
public:
    CHBMessageStream();
    CHBMessageStream(const CHBMessageStream &other);
    ~CHBMessageStream();
    CHBMessageStream &operator=(const CHBMessageStream &other) __asm__("FUN_0807d6b4");
};

class CHBFuncTimer {
public:
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_id != 0; }

    int m_0;
    int m_4;
    int m_8;
    int m_id;
};

class CHBParameterList {
public:
    int indexOf(CHBParameter *parameter) __asm__("FUN_0809e060");
    int count() __asm__("FUN_0809e080");
    CHBParameter *at(int index) __asm__("FUN_0809e138");

    int m_0;
    int m_count;
    int m_capacity;
    CHBParameter **m_data;
    CHBParameter *m_default;
};

class CHBParameterMask {
public:
    int isSet(int index) __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");
    CHBParameter *first(CHBParameterList *parameters) __asm__("FUN_0809b5cc");
    void clear() __asm__("FUN_0809b7b8");
    int count() __asm__("FUN_0809b7f4");

    int m_0;
    int m_size;
    unsigned char *m_data;
};

class CHBLogFuncEvent {
public:
    CHBLogFuncEvent(int type);
    ~CHBLogFuncEvent();

    int m_type;
    unsigned short m_device;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_16;
};

class CHBLogDevBase {
public:
    unsigned short address() const { return m_fblockId << 8 | m_instanceId; }
    int isConnected() const { return m_queueId != 0x7fff; }

    int m_0;
    unsigned char m_fblockId;
    unsigned short m_queueId;
    char m_pad8[56];
    unsigned char m_instanceId;
};

class CHBLogFuncConfig {
public:
    int m_0;
    int m_notificationTimeout;
    int m_8;
    int m_timeout;
    char m_pad16[44];
    int m_busyTimeout;
    int m_maxBusyRetries;
    int m_68;
    int m_72;
    int m_retryTimeout;
    int m_maxRetries;
    int m_references;
};

enum MessageStatus {
    MESSAGE_STATUS_0 = 0,
    MESSAGE_STATUS_41 = 41
};

struct CHBLogFuncMessage {
    int m_0;
    unsigned short m_functionId;
    unsigned char m_opType;
    int m_8;
    CHBMessageStream m_stream;
    int m_36;
    MessageStatus m_status;
};

class CHBLogFuncBase {
public:
    virtual ~CHBLogFuncBase();
    virtual void onTimer(int timer);
    virtual void vf0c();
    virtual int processEvent(CHBLogFuncMessage *message);
    virtual void vf14();
    virtual void vf18();
    virtual void readERRORMessage(CHBMessageStream *stream);
    virtual int sendMessage(CHBMessageStream *stream, int opType);
    virtual void vf24();
    virtual void vf28();
    virtual int sendAvailableMessage();
    virtual void sendError(int opType, int code, CHBMessageStream info);
    virtual void sendErrorByte(int opType, int code, unsigned char info);
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();

    int supports(int flags) const __asm__("FUN_08c6d424");
    CHBLogDevBase *device() const __asm__("FUN_08c5a9e0");
    void startRetryTimer() __asm__("FUN_08c6d4a8");
    void notify(CHBLogFuncEvent *event) __asm__("FUN_08c6dc64");
    void stopNotificationTimer() __asm__("FUN_08c6d8f8");
    void startNotificationTimer() __asm__("FUN_08c6d86c");
    int functionId() const __asm__("FUN_08186e88");
    void startResponseTimer()
    {
        if (!m_responseTimer.isActive() && m_config->m_timeout)
            m_responseTimer.start(m_config->m_timeout, 1);
    }

    char m_pad4[20];
    unsigned short m_functionId;
    int m_flags;
    char m_pad32[32];
    CHBFuncTimer m_responseTimer;
    char m_pad80[32];
    CHBFuncTimer m_busyTimer;
    int m_busyRetries;
    int m_busyRetryLimit;
    CHBLogFuncConfig *m_config;
    int m_140;
    CHBMessageStream m_lastMessage;
    unsigned char m_lastOpType;
    CHBLogDevBase *m_device;
    MessageStatus m_lastStatus;
    int m_180;
    char m_pad184[24];
    CHBFuncTimer m_retryTimer;
    int m_retryActive;
    int m_timesNotification;
    int m_notifiable;
};

class CHBLogFuncProperty : public CHBLogFuncBase {
public:
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    int processEvent(CHBLogFuncMessage *message);
    int sendAvailableMessage();
    int clearNotification() __asm__("FUN_08c5d4d0");
    int setNotification() __asm__("FUN_08c5d65c");

    CHBParameterList m_setParams;
    CHBParameterList m_incParams;
    CHBParameterList m_decParams;
    CHBParameterList m_setGetParams;
    CHBParameterList m_getParams;
    CHBParameterList m_statusParams;
    int m_356;
    int m_360;
    int m_364;
    int m_368;
    int m_372;
    CHBParameterMask m_setMask;
    CHBParameterMask m_getMask;
    CHBParameterMask m_incMask;
    CHBParameterMask m_decMask;
};

#endif
