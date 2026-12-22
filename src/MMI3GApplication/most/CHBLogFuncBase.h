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
    ERROR_PARAMETER_NOT_AVAILABLE = 7,
    ERROR_OPTYPE_NOT_AVAILABLE = 4,
    ERROR_FUNCTION_SPECIFIC = 32
};

enum {
    SUPPORTS_SET = 1,
    SUPPORTS_GET = 2,
    SUPPORTS_SETGET = 4,
    SUPPORTS_INC = 8,
    SUPPORTS_DEC = 16,
    SUPPORTS_STATUS = 0x1000,
    SUPPORTS_ERROR = 0x8000
};

class CHBMessageStream : public CHBStream {
public:
    CHBMessageStream();
    CHBMessageStream(int capacity);
    CHBMessageStream(const CHBMessageStream &other);
    ~CHBMessageStream();
    CHBMessageStream &operator=(const CHBMessageStream &other) __asm__("FUN_0807d6b4");
    void rewind() __asm__("FUN_0807d984");
    void clear()
    {
        m_size = 0;
        m_position = 0;
    }
};

class CHBLogFuncBase;

class CHBFuncTimer {
public:
    CHBFuncTimer(CHBLogFuncBase *owner);
    ~CHBFuncTimer();
    static int matches(int timerId, CHBFuncTimer *timer) __asm__("FUN_080949b0");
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
    CHBParameterList();
    ~CHBParameterList();
    int indexOf(CHBParameter *parameter) __asm__("FUN_0809e060");
    int count() __asm__("FUN_0809e080");
    void reserve(int count) __asm__("FUN_0809e120");
    CHBParameter *at(int index) __asm__("FUN_0809e138");
    void append(CHBParameter *parameter) __asm__("FUN_0809e178");

    int m_0;
    int m_count;
    int m_capacity;
    CHBParameter **m_data;
    CHBParameter *m_default;
};

class CHBParameterMask {
public:
    CHBParameterMask();
    ~CHBParameterMask();
    int isSet(int index) __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");
    void resize(int size, int keep) __asm__("FUN_0809b69c");
    CHBParameter *first(CHBParameterList *parameters) __asm__("FUN_0809b5cc");
    int contains(CHBParameter *parameter, CHBParameterList *parameters) __asm__("FUN_0809b640");
    void clear() __asm__("FUN_0809b7b8");
    int count() __asm__("FUN_0809b7f4");

    int m_0;
    int m_size;
    unsigned char *m_data;
};

class CHBLogFuncEvent {
public:
    CHBLogFuncEvent(int type);
    CHBLogFuncEvent(int type, unsigned short device, unsigned short functionId, int handle);
    ~CHBLogFuncEvent();

    int m_type;
    unsigned short m_device;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_16;
};

class CHBLogFuncBase;

class CHBEventHandler;

class CHBLogDevHandlers {
public:
    CHBLogDevHandlers(int capacity, int ordered);
    ~CHBLogDevHandlers();
    CHBEventHandler *&at(int index) __asm__("FUN_08c6e804");
    int insert(CHBEventHandler *const &handler) __asm__("FUN_08c6eb08");
    CHBEventHandler *const &first(int index) const __asm__("FUN_08c6e70c");
    int lowerBound(CHBEventHandler *const &handler) const __asm__("FUN_08c6e884");
    int indexOf(CHBEventHandler *const &handler) __asm__("FUN_08c6e8c4");
    void insertAt(int index, int count, CHBEventHandler *const *handlers) __asm__("FUN_08c6ea08");

    int m_count;
    int m_capacity;
    CHBEventHandler **m_data;
    CHBEventHandler *m_default;
    int m_multi;
    int m_20;
};

struct CHBLogDevFunction {
    unsigned short m_functionId;
    CHBLogFuncBase *m_function;
};

class CHBLogDevFunctions {
public:
    CHBLogDevFunctions();
    ~CHBLogDevFunctions();
    int count() const { return m_count; }
    int find(const unsigned short &functionId) __asm__("FUN_081abe88");
    CHBLogDevFunction &at(int index) __asm__("FUN_08c6e7f0");
    int insert(const unsigned short &functionId, CHBLogFuncBase *const &function) __asm__("FUN_081ac20c");
    void add(const unsigned short &functionId, CHBLogFuncBase *const &function) __asm__("FUN_08c6f088");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");

    int m_count;
    int m_pad4[6];
};

class CHBLogDevInfo {
public:
    CHBLogDevInfo();
    ~CHBLogDevInfo();
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");

    int m_0;
};

struct CHBLogDevMessage;
class CHBLogFuncNotificationCheck;
class CHBLogFuncDynArrayIns;
class CHBLogFuncDynArrayDel;
class CHBLogFuncRemoveDataChannel;

class CHBLogDevBase {
public:
    CHBLogDevBase(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler);
    virtual ~CHBLogDevBase();
    virtual CHBLogFuncDynArrayIns *dynArrayIns();
    virtual CHBLogFuncDynArrayDel *dynArrayDel();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual CHBLogFuncRemoveDataChannel *removeDataChannel();
    virtual void connect(unsigned short queueId, unsigned short nodeId);
    virtual void disconnect();
    virtual void processMessage(CHBLogDevMessage *message);
    virtual CHBLogFuncBase *createFunction(int functionId);

    unsigned short address() const { return m_fblockId << 8 | m_instanceId; }
    unsigned short eventAddress() const { return m_instanceId | m_fblockId << 8; }
    int isConnected() const { return m_queueId != 0x7fff; }
    int renameFunction(unsigned short oldId, CHBLogFuncBase *function) __asm__("FUN_08c6f8f4");
    void forwardToHandlers(CHBLogFuncEvent *event) __asm__("FUN_08c6eb70");
    void setInfo(const CHBLogDevInfo &info) __asm__("FUN_08c6ebcc");
    void addHandler(CHBEventHandler *handler) __asm__("FUN_08c6ecd0");
    CHBLogFuncBase *function(unsigned short functionId) __asm__("FUN_08c6f0ec");
    void removeFunctionHandler(CHBEventHandler *handler) __asm__("FUN_08c6f160");
    void addFunctionHandler(CHBEventHandler *handler) __asm__("FUN_08c6f1bc");
    int sendNotification(unsigned char control, unsigned short first, unsigned short second, unsigned short third,
        unsigned short fourth) __asm__("FUN_08c6f218");
    int clearNotifications(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth)
        __asm__("FUN_08c6f598");
    int setNotifications(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth)
        __asm__("FUN_08c6f5c4");
    int sendNotificationToAll(unsigned char control) __asm__("FUN_08c6f5f0");
    void setNotificationCheck(int enabled) __asm__("FUN_08c6f944");

    unsigned char m_fblockId;
    unsigned short m_queueId;
    CHBLogDevHandlers m_handlers;
    CHBLogDevFunctions m_functions;
    int m_checkNotifications;
    unsigned char m_instanceId;
    unsigned short m_nodeId;
    int m_68;
    CHBLogFuncNotificationCheck *m_notificationCheck;
    CHBLogDevInfo m_info;
};

class CHBLogFuncConfig {
public:
    CHBLogFuncConfig(unsigned notificationTimeout, int maxNotifications, unsigned timeout, unsigned methodTimeout,
        unsigned timeout40, int retries40, unsigned timeout41, int retries41, unsigned timeout42, int retries42,
        unsigned timeout7, int retries7, unsigned timeout6, int retries6, unsigned busyTimeout, int maxBusyRetries,
        unsigned p68, unsigned p72, unsigned retryTimeout, int maxRetries);
    CHBLogFuncConfig(const CHBLogFuncConfig &other);
    virtual ~CHBLogFuncConfig();

    int isGreater(const CHBLogFuncConfig &other) const __asm__("FUN_08c6d308");

    unsigned m_notificationTimeout;
    int m_maxNotifications;
    unsigned m_timeout;
    unsigned m_methodTimeout;
    unsigned m_timeout40;
    int m_retries40;
    unsigned m_timeout41;
    int m_retries41;
    unsigned m_timeout42;
    int m_retries42;
    unsigned m_timeout7;
    int m_retries7;
    unsigned m_timeout6;
    int m_retries6;
    unsigned m_busyTimeout;
    int m_maxBusyRetries;
    unsigned m_68;
    unsigned m_72;
    unsigned m_retryTimeout;
    int m_maxRetries;
    int m_references;
};

enum MessageStatus {
    MESSAGE_STATUS_0 = 0,
    MESSAGE_STATUS_2 = 2,
    MESSAGE_STATUS_3 = 3,
    MESSAGE_STATUS_4 = 4,
    MESSAGE_STATUS_17 = 17,
    MESSAGE_STATUS_41 = 41
};

struct CHBLogFuncMessage {
    union {
        int m_0;
        struct {
            unsigned short m_queueId;
            unsigned char m_fblockId;
            unsigned char m_instanceId;
        };
    };
    unsigned char m_functionIdHigh;
    unsigned char m_functionIdLow;
    unsigned char m_opType;
    int m_8;
    CHBMessageStream m_stream;
    int m_36;
    MessageStatus m_status;
};

struct CHBLogDevMessage {
    int m_0[10];
    CHBLogFuncMessage m_message;
};

class CHBTimerEvent {
public:
    int m_0[5];
    int m_timerId;
};

class CHBHandlerList {
public:
    int indexOf(CHBEventHandler *const &handler) __asm__("FUN_0807be4c");
    void append(CHBEventHandler *const &handler) __asm__("FUN_0805f580");
    void remove(CHBEventHandler *const &handler) __asm__("FUN_0807bf28");
    CHBEventHandler *&at(int index) __asm__("FUN_0805f3e4");

    int m_count;
    int m_capacity;
    CHBEventHandler **m_data;
    CHBEventHandler *m_default;
};

class CHBLogFuncIndication {
public:
    static CHBLogFuncIndication *create(const CHBLogFuncEvent &event) __asm__("FUN_080671e8");
    virtual ~CHBLogFuncIndication();
    virtual void vf08();
    virtual void send();

    CHBEventHandler *m_receiver;
};

class CHBLogFuncBase {
public:
    CHBLogFuncBase(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncBase();
    virtual void onTimer(CHBTimerEvent *event);
    virtual void reset();
    virtual int processEvent(CHBLogFuncMessage *message);
    virtual int notificationsEnabled();
    virtual void retryNotification();
    virtual void readERRORMessage(CHBMessageStream *stream);
    virtual int sendMessage(CHBMessageStream *stream, int opType);
    virtual void vf24();
    virtual void vf28();
    virtual int sendAvailableMessage();
    virtual void sendError(int opType, unsigned char code, CHBMessageStream info);
    virtual void sendErrorByte(int opType, unsigned char code, unsigned char info);
    virtual void onError();
    virtual void onHandleEvent(unsigned short handle);
    virtual void onHandleRemoved(unsigned short handle);
    virtual void stopProcessingTimer();
    virtual void stopBusyTimer();

    int supports(int flags) const __asm__("FUN_08c6d424");
    CHBLogDevBase *device() const __asm__("FUN_08c5a9e0");
    int isErrorPending() const __asm__("FUN_0843cf3c");
    void addHandler(CHBEventHandler *handler) __asm__("FUN_08c6dc20");
    void removeHandler(CHBEventHandler *handler) __asm__("FUN_08c6e32c");
    int setFunctionId(unsigned short functionId) __asm__("FUN_08c6d950");
    void stopRetryTimer() __asm__("FUN_08c6d47c");
    void abortRetries() __asm__("FUN_08c6d534");
    void startRetryTimer() __asm__("FUN_08c6d4a8");
    void notify(CHBLogFuncEvent *event) __asm__("FUN_08c6dc64");
    void stopNotificationTimer() __asm__("FUN_08c6d8f8");
    void startNotificationTimer() __asm__("FUN_08c6d86c");
    void abort() __asm__("FUN_08c6d82c");
    int isNotificationCheckNeeded() __asm__("FUN_08c80fb8");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
    void setDevice(CHBLogDevBase *device) __asm__("FUN_08186e9c");
    int functionId() const __asm__("FUN_08186e88");
    void startResponseTimer()
    {
        if (!m_responseTimer.isActive() && m_config->m_timeout)
            m_responseTimer.start(m_config->m_timeout, 1);
    }

    void resetRetries()
    {
        if (m_retryTimer.isActive()) {
            m_retryTimer.stop();
            m_retries = 0;
            m_confirmed = 1;
        }
    }
    void resetBusyRetries()
    {
        if (m_busyRetryLimit) {
            m_busyTimer.stop();
            m_busyRetries = 0;
        }
    }
    void stopResponseTimer()
    {
        if (m_responseTimer.isActive() && m_config->m_timeout)
            m_responseTimer.stop();
    }

    int m_4[3];
    int m_16;
    int m_20;
    unsigned short m_functionId;
    int m_flags;
    unsigned char m_errorCode;
    CHBMessageStream m_errorInfo;
    int m_errorReceived;
    CHBFuncTimer m_responseTimer;
    CHBFuncTimer m_resultTimer;
    CHBFuncTimer m_processingTimer;
    CHBFuncTimer m_busyTimer;
    int m_busyRetries;
    int m_busyRetryLimit;
    CHBLogFuncConfig *m_config;
    int m_confirmed;
    CHBMessageStream m_lastMessage;
    unsigned char m_lastOpType;
    CHBLogDevBase *m_device;
    MessageStatus m_lastStatus;
    int m_180;
    int m_priority;
    int m_messageRetries;
    CHBHandlerList m_handlers;
    CHBFuncTimer m_retryTimer;
    int m_retries;
    int m_timesNotification;
};

class CHBLogFuncProperty : public CHBLogFuncBase {
public:
    CHBLogFuncProperty(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncProperty();
    virtual int canCreateSETMessage();
    virtual int canCreateSETGETMessage();
    virtual int canCreateGETMessage();
    virtual int canCreateINCMessage();
    virtual int canCreateDECMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSTATUSMessage(CHBMessageStream *stream);

    int processEvent(CHBLogFuncMessage *message);
    int sendAvailableMessage();
    int setChanged(CHBParameter *parameter) __asm__("FUN_08c5d46c");
    int clearNotification() __asm__("FUN_08c5d4d0");
    int setNotification() __asm__("FUN_08c5d65c");

    int m_notifiable;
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
