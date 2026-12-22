#ifndef CHBFUNCTIONPROPSINGLE_H
#define CHBFUNCTIONPROPSINGLE_H

#pragma interface
#include "CHBLogFuncBase.h"

const void *streamData(const CHBMessageStream *stream) __asm__("FUN_0807d964");

class CHBFunctionEvent {
public:
    CHBFunctionEvent(int type);
    CHBFunctionEvent(int type, unsigned short device, unsigned short functionId, int receiver, long long requestId);
    ~CHBFunctionEvent();

    int m_type;
    unsigned short m_device;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_receiver;
    long long m_requestId;
    unsigned short m_count;
    unsigned short m_30;
    int m_32;
};

class CHBFunctionBlock {
public:
    unsigned short address() const { return m_fblockId << 8 | m_instanceId; }

    int m_0;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    int m_8[43];
    int m_state;
};

class CHBFunctionBase {
public:
    CHBFunctionBase();
    virtual ~CHBFunctionBase();
    virtual void reset();
    virtual int vf0c(CHBLogFuncMessage *message, int receiver);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void sendMessage(CHBMessageStream *stream, int opType);
    virtual void vf2c();
    virtual int vf30();
    virtual int vf34();
    virtual void notify(CHBFunctionEvent *event);
    virtual void vf3c();
    virtual void vf40(unsigned long long session);

    int send() __asm__("FUN_08099b1a");
    void setPendingError(unsigned char code) __asm__("FUN_08099b74");
    void setPendingErrorInfo(int info) __asm__("FUN_08099b90");
    void registerClient(CHBEventHandler *client) __asm__("FUN_08099e90");
    void unregisterClient(CHBEventHandler *client) __asm__("FUN_0809a75c");
    void notifyClients(CHBFunctionEvent *event) __asm__("FUN_08099ed4");
    int supports(int flags) const __asm__("FUN_08099b04");
    int isReplyPending() const { return m_replyPending; }
    int isErrorPending() const { return m_errorPending; }
    CHBFunctionBlock *block() const __asm__("FUN_0809940c");
    int isCompletelyRead(CHBMessageStream *stream) __asm__("FUN_08099c9c");
    void storeError(unsigned char code, const unsigned char &opType, CHBMessageStream *info)
    {
        m_errorCode = code;
        m_errorInfo.clear();
        m_errorInfo.writeByte(opType);
        if (streamData(info) && info->m_size)
            m_errorInfo.write(streamData(info), info->m_size);
    }
    void storeError(unsigned char code, const unsigned char &opType)
    {
        m_errorCode = code;
        m_errorInfo.clear();
        m_errorInfo.writeByte(opType);
    }
    void sendStoredError(int opType, int receiver) __asm__("FUN_08099bec");
    void sendError(unsigned char code, CHBMessageStream info, int receiver) __asm__("FUN_08099f38");
    void sendLengthError(int receiver) __asm__("FUN_0809a0ec");
    void sendOpTypeError(unsigned char code, unsigned char opType, int receiver, CHBMessageStream *stream) __asm__("FUN_0809a154");
    void sendParameterError(int error, int position, unsigned char opType, int receiver, CHBMessageStream *stream, unsigned start,
        unsigned end) __asm__("FUN_0809a298");
    void sendOpTypeError(unsigned char code, unsigned char opType, int receiver) __asm__("FUN_0809a464");

    int m_4[2];
    int m_repliesToSender;
    unsigned short m_functionId;
    int m_20;
    unsigned char m_errorCode;
    CHBMessageStream m_errorInfo;
    unsigned char m_pendingErrorCode;
    CHBMessageStream m_pendingErrorInfo;
    int m_80;
    int m_errorPending;
    CHBFunctionBlock *m_block;
    int m_replyPending;
    int m_receiver;
    int m_100[2];
    int m_retries;
    int m_priority;
    CHBHandlerList m_clients;
    int m_132;
    int m_136;
};

class CHBFunctionListeners {
public:
    int count() const { return m_count; }
    int indexOf(const int &listener) const __asm__("FUN_08080b28");
    void append(const int &listener) __asm__("FUN_0806dfe8");
    void remove(const int &listener) __asm__("FUN_08080bb8");
    void remove(int first, int last) __asm__("FUN_08080b58");
    const int &first(int index) const __asm__("FUN_080a0610");
    const int &at(int index) const __asm__("FUN_08073230");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CHBFunctionProperty : public CHBFunctionBase {
public:
    CHBFunctionProperty();
    virtual int vf0c(CHBLogFuncMessage *message, int receiver) __asm__("FUN_080a095c");
    virtual int vf30() __asm__("FUN_080a0cf4");
    virtual int sendAutoStatus(int receiver, int single) __asm__("FUN_080a0e60");
    virtual int canCreateSTATUSMessage();
    virtual void vf4c();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);
    virtual void statusSent() __asm__("FUN_080a036c");
    virtual void beforeStatus() __asm__("FUN_080a03dc");

    int checkStatusValid() __asm__("FUN_080a0304");
    int hasNotificationListener(unsigned short address) __asm__("FUN_080a0644");
    void removeNotificationListeners() __asm__("FUN_080a06a4");
    void addNotificationListener(int listener) __asm__("FUN_080a0760");
    void notifyReceivers(CHBMessageStream *stream, int opType) __asm__("FUN_080a0b98");
    void sendMethodError(unsigned char opType, CHBMessageStream *stream, int receiver) __asm__("FUN_080a07ec");
    int sendNotificationReply(int receiver) __asm__("FUN_080a1070");
    void reportStatus(MessageStatus status, const int &receiver);
    int readNotification(unsigned char control, int receiver) __asm__("FUN_080a1218");

    CHBParameterList m_statusParams;
    CHBParameterList m_160;
    CHBParameterMask m_statusMask;
    int m_notifiable;
    int m_196;
    int m_autoStatus;
    int m_204;
    CHBFunctionListeners m_listeners;
    int m_224;
    int m_228;
};

class CHBFunctionPropSingle : public CHBFunctionProperty {
public:
    virtual int canCreateSTATUSMessage();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);

    int areValid(CHBParameterList *parameters) __asm__("FUN_08c6fb50");
    int send(int opType) __asm__("FUN_08c6fba4");

    int m_232;
    CHBParameter *m_setGetParameter;
    CHBParameter *m_parameter;
    CHBParameter *m_incParameter;
    CHBParameter *m_decParameter;
};

#endif
