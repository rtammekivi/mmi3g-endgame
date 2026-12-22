#ifndef CHBIPCBASE_H
#define CHBIPCBASE_H

#include "CHBIpcMessage.h"
#include "CHBString.h"

#pragma interface

extern int ipcConnected __asm__("d_09a5c900");
extern int ipcAvailable __asm__("d_09a5c904");
extern int ipcHandle __asm__("d_09a5c908");
extern unsigned short ipcContextId __asm__("d_09a5c90c");

class CGSwdlIpcWorkerNotificationEvent {
public:
    CHBIpcMessage message() const { return m_data.message(); }

private:
    class Data {
    public:
        CHBIpcMessage message() const __asm__("FUN_08fa516c");

    private:
        CHBIpcMessage m_message;
    };

    int m_0[5];
    Data m_data;
};

class CHBIpcEventClient {
public:
    CHBIpcEventClient();
    virtual ~CHBIpcEventClient();
    virtual void processEvent(CGSwdlIpcWorkerNotificationEvent *event);

private:
    int m_4[4];
};

class CHBIpcBase : public CHBIpcEventClient {
public:
    CHBIpcBase(const CHBString &channel);
    virtual ~CHBIpcBase();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual void processEvent(CGSwdlIpcWorkerNotificationEvent *event) __asm__("FUN_08fa51e4");
    virtual CHBString contextName();
    virtual unsigned char headerLength();
    virtual void handleError(int errorCode);
    virtual void finishJob(int errorCode, int waitForThread);
    virtual void handleMessage(CHBIpcMessage &message);

    unsigned char diagParser(const CHBIpcCommand *commands, const void *message, unsigned char *code) __asm__("FUN_08fa524c");
    int readShort(const unsigned char *data) __asm__("FUN_08f9ea78");
    void writeData() __asm__("FUN_08fa52d4");
    void sendKWPString(int command) __asm__("FUN_08fa53a4");
    void openChannel() __asm__("FUN_08fa5768");

protected:
    void stopWorker() __asm__("FUN_08f9ea98");
    void unregister() __asm__("FUN_08fa5190");

    CHBIpcMessage m_message;
    unsigned m_size;
    unsigned m_address;
    unsigned m_position;
    unsigned m_blockSize;
    unsigned char m_retries;
    unsigned char *m_buffer;
    CHBString m_300;
    CHBString m_channel;
};

#endif
