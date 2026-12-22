#ifndef CHBFUNCTIONPROPSINGLE_H
#define CHBFUNCTIONPROPSINGLE_H

#pragma interface
#include "CHBLogFuncBase.h"

const void *streamData(const CHBMessageStream *stream) __asm__("FUN_0807d964");

class CHBFunctionEvent {
public:
    CHBFunctionEvent(int type);
    CHBFunctionEvent(int type, unsigned short device, unsigned short functionId, int receiver, long long time);
    ~CHBFunctionEvent();

    int m_type;
    unsigned short m_device;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_receiver;
    long long m_time;
    unsigned short m_28;
    unsigned short m_30;
    int m_32;
};

class CHBFunctionBlock {
public:
    unsigned short address() const { return m_fblockId << 8 | m_instanceId; }

    int m_0;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
};

class CHBFunctionBase {
public:
    virtual ~CHBFunctionBase();
    virtual void vf08();
    virtual void vf0c();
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
    virtual void vf40();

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

class CHBFunctionProperty : public CHBFunctionBase {
public:
    virtual int sendAutoStatus(int receiver, int single);
    virtual int canCreateSTATUSMessage();
    virtual void vf4c();
    virtual void writeParams(CHBMessageStream *stream, CHBParameterList *parameters);
    virtual void readSETMessage(CHBMessageStream *stream, int receiver);
    virtual void readSETGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readGETMessage(CHBMessageStream *stream, int receiver);
    virtual void readINCMessage(CHBMessageStream *stream, int receiver);
    virtual void readDECMessage(CHBMessageStream *stream, int receiver);
    virtual void statusSent();
    virtual void beforeStatus();

    void notifyReceivers(CHBMessageStream *stream, int opType) __asm__("FUN_080a0b98");

    CHBParameterList m_statusParams;
    CHBParameterList m_160;
    CHBParameterMask m_statusMask;
    int m_notifiable;
    int m_196;
    int m_autoStatus;
    int m_204[5];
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
