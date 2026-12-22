#ifndef CIOCONTROLLERPRESCTRL_H
#define CIOCONTROLLERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

extern const char devicePath[] __asm__("s_096a5b98");

class CPersistenceData {
public:
    CPersistenceData();
    CPersistenceData(const CPersistenceData &other);
    ~CPersistenceData();
    char &at(int index) __asm__("FUN_0835cd80");
    const char &at(int index) const __asm__("FUN_0832be04");
    void append(const char &value) __asm__("FUN_0832bf24");
    int size() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

struct CIoctrlMessage {
    unsigned char m_domain;
    unsigned char m_reserved;
    unsigned char m_opType;
    unsigned char m_id;
    CPersistenceData m_data;
};

class CHBIpc {
public:
    CHBIpc();
    ~CHBIpc();
    int isOpen() __asm__("FUN_08082e38");
    int lastError() __asm__("FUN_08082e10");
    int open(const char *path, int mode) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int read(void *data, int size, int timeout) __asm__("FUN_0808008c");
    int write(const void *data, int size, int timeout) __asm__("FUN_0808017c");

private:
    int m_0[3];
};

class CHBEvent {
public:
    CHBEvent();
    virtual ~CHBEvent();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    int m_4[4];
};

class CIOControllerEvent : public CHBEvent {
public:
    CIOControllerEvent(const CIoctrlMessage &message);
    virtual ~CIOControllerEvent();

    CIoctrlMessage m_message;
};

class CIOControllerEventConsumer {
public:
    CIOControllerEventConsumer();
    virtual ~CIOControllerEventConsumer();
    virtual void onEvent();
    void subscribe() __asm__("FUN_088d4938");
    void unsubscribe() __asm__("FUN_088d48ec");
    int m_4[3];
};

class CIOControllerWorkerThread {
public:
    static unsigned short start(const char *name) __asm__("FUN_088d4cb4");
    static void publish(const CIoctrlMessage &message) __asm__("FUN_088d5874");
    int execute() __asm__("FUN_088d5894");

private:
    int m_0[11];
    CHBIpc m_ipc;
};

int hbCancelThread(int thread) __asm__("FUN_080836a4");

class CHBThreadHandle {
public:
    enum { NONE = 0x7fff };

    CHBThreadHandle() : m_id(NONE) {}
    void cancel()
    {
        if (m_id != NONE) {
            hbCancelThread(m_id);
            m_id = NONE;
        }
    }

    unsigned short m_id;
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    virtual void onDebugCommand();
    int m_4[4];
};

class CSPHIOControllerStub {
public:
    CSPHIOControllerStub();
    virtual ~CSPHIOControllerStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void s4();
    virtual void onRequestIoctrl();
    virtual void responseIoctrl(const unsigned char &domain, const unsigned char &opType, const unsigned char &id,
                                const int &result, const CPersistenceData &data);
    virtual void s7();
    virtual void s8();
    int m_4[31];
};

class CIOControllerPresCtrl : public CHBDebugClient, public CSPHIOControllerStub, public CIOControllerEventConsumer {
public:
    CIOControllerPresCtrl();
    virtual ~CIOControllerPresCtrl();
    virtual void requestIoctrl(const unsigned char &domain, const unsigned char &opType, const unsigned char &id,
                               const CPersistenceData &data) __asm__("FUN_088d4e84");
    virtual void processEvent(const CIOControllerEvent *event) __asm__("FUN_088d5200");

private:
    CHBIpc m_ipc;
    CHBThreadHandle m_thread;
};

class CIOControllerBroker;

struct CIOControllerNotification {
    int m_0[5];
    const CIOControllerBroker *m_broker;
    int m_result;
    unsigned m_id;
};

class CSPHIOControllerClient {
public:
    CSPHIOControllerClient();
    virtual ~CSPHIOControllerClient();
    virtual void onEvent();
    int m_4[3];
};

class CIOControllerNotificationConsumer : public CHBDebugClient, public CSPHIOControllerClient {
public:
    CIOControllerNotificationConsumer();
    virtual ~CIOControllerNotificationConsumer();
    virtual void processEvent(const CIOControllerNotification *event) __asm__("FUN_088d4d18");
};

class CIOControllerBroker {
public:
    static CIOControllerBroker *attach(const char *name) __asm__("FUN_0918137c");
    void request(unsigned id, CSPHIOControllerClient *client) __asm__("FUN_09181420");
    void requestIoctrl(unsigned char domain, unsigned char opType, unsigned char id, const CPersistenceData &data)
        __asm__("FUN_09181874");
    const unsigned char &domain() const { return m_domain; }
    const unsigned char &opType() const { return m_opType; }
    const unsigned char &id() const { return m_id; }
    const int &error() const { return m_error; }
    const CPersistenceData &data() const { return m_data; }

private:
    int m_0[35];
    unsigned char m_domain;
    unsigned char m_opType;
    unsigned char m_id;
    int m_error;
    CPersistenceData m_data;
};

#endif
