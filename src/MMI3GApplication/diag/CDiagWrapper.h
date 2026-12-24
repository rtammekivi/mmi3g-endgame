#ifndef CDIAGWRAPPER_H
#define CDIAGWRAPPER_H

#pragma interface

#include "CHBString.h"
#include "diagLog.h"

class CDiagParameters;
class CDiagTransport;

typedef __SIZE_TYPE__ size_t;

void *operator new(size_t size) throw();

class CDiagKey {
public:
    CDiagKey(int scope, int id, int subIndex, unsigned char operation);
    CDiagKey &operator=(const CDiagKey &other) __asm__("FUN_08fd71c6");
    int operator<(const CDiagKey &other) const __asm__("FUN_08fd71f2");

private:
    int m_scope;
    int m_id;
    int m_index;
    unsigned char m_operation;
};

class CDiagClient {
public:
    virtual ~CDiagClient();
    virtual CHBString clientName() const = 0;
    virtual int onRequest(int scope, int id, CDiagParameters *parameters, unsigned char operation) = 0;
};

class CDiagClientList {
public:
    CDiagClientList();
    CDiagClientList(const CDiagClientList &other);
    ~CDiagClientList();
    int count() const { return m_count; }
    CDiagClient *&at(int index) __asm__("FUN_08fd737c");
    void remove(int first, int last) __asm__("FUN_08fd751c");
    void append(CDiagClient *const &client) __asm__("FUN_08fd7aac");

private:
    int m_count;
    int m_capacity;
    CDiagClient **m_clients;
    CDiagClient *m_default;
};

struct CDiagClientEntry {
    CDiagKey m_key;
    CDiagClientList *m_clients;
};

class CDiagClientMap {
public:
    int find(const CDiagKey &key) __asm__("FUN_08fd8278");
    CDiagClientEntry &at(int index) __asm__("FUN_08fd7508");
    int set(const CDiagKey &key, CDiagClientList *const &clients) __asm__("FUN_08fd8798");
    void remove(int index) __asm__("FUN_08fd8364");

private:
    int m_0[10];
};

class CDiagHandler {
public:
    CDiagHandler(short operation, void *context);
    ~CDiagHandler();

private:
    short m_operation;
    void *m_context;
};

struct CDiagHandlerEntry {
    int m_id;
    CDiagHandler *m_handler;
};

class CDiagHandlerMap {
public:
    int find(const int &id) __asm__("FUN_08fd7bfc");
    CDiagHandlerEntry &at(int index) __asm__("FUN_08fd7484");
    int remove(const int &id) __asm__("FUN_08fd7e28");
    int insert(const int &id, CDiagHandler *const &handler) __asm__("FUN_08fd80bc");

private:
    int m_0[7];
};

class CDiagTransport {
public:
    virtual ~CDiagTransport();
    virtual void sendRequest(int operation, int scope, int id, short subIndex, CDiagParameters *parameters, int type);
    virtual int sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
                          CDiagParameters *&result);
};

class CDiagWrapperImpl {
public:
    CDiagClient *nextClient(CDiagClientList *clients, int operation, int first, int *more) __asm__("FUN_08fd757c");
    void setHandler(int id, void *context, short operation) __asm__("FUN_08fd80f8");
    int receive(int scope, int id, int subIndex, unsigned char operation, CDiagParameters *parameters, int unused,
                int isDenied)
        __asm__("FUN_08fd837c");
    int registerClient(int scope, int id, int subIndex, unsigned char operation, CDiagClient *client, int unique)
        __asm__("FUN_08fd87d4");
    int unregisterClient(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client, int keep,
                         int confirm)
        __asm__("FUN_08fd8de8");
    int sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
                  CDiagParameters *&result) __asm__("FUN_08fd7274");
    int notify(int scope, int id, int subIndex, short operation) __asm__("FUN_08fd89c0");

private:
    CDiagTransport *m_transport;
    int m_4[7];
    CDiagHandlerMap m_handlers;
    CDiagClientMap m_clients;
    unsigned short m_next;
};

class CDiagWrapper {
public:
    static CDiagWrapper *instance() __asm__("FUN_08fd7810");
    void setTransport(CDiagTransport *transport) __asm__("FUN_08fd72e0");
    int receive(int scope, int id, int subIndex, unsigned char operation, CDiagParameters *parameters, int unused,
                int isDenied)
        __asm__("FUN_08fd84b4");
    int notify(int scope, int id, int subIndex, short operation) __asm__("FUN_08fd8a38");
    int sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
                  CDiagParameters *&result) __asm__("FUN_08fd72c8");
    int localBytes(int id, unsigned short *size, unsigned char **bytes) __asm__("FUN_08fd7c94");
    unsigned localValue(int id) __asm__("FUN_08fd7cec");
    void setLocalValue(int id, int value) __asm__("FUN_08fd7d7c");
    void setLocalBytes(int id, unsigned char *bytes, unsigned short size) __asm__("FUN_08fd81a4");
    int reset(int scope, int id, int subIndex, CDiagClient *client) __asm__("FUN_08fd8524");
    int setMode(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8924");
    int clear(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd89a8");
    int request(int operation, int scope, int id, short subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8a38");
    int deactivateErrorCode(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8ac0");
    int activateErrorCode(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8b44");
    int closeFile(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8bc8");
    int openFile(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8c4c");
    int writeFile(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8cd0");
    int readFile(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8d50");
    int requestFileSize(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client)
        __asm__("FUN_08fd8dd0");
    int unregisterClient(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client, int keep,
                         int confirm) __asm__("FUN_08fd8f2c");
    int registerClient(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client, int isLocal)
        __asm__("FUN_08fd8fb8");
    int get(int scope, int id, int subIndex, CDiagParameters *parameters, int type, CDiagClient *client)
        __asm__("FUN_08fd9038");
    int set(int scope, int id, int subIndex, CDiagParameters *parameters, CDiagClient *client, int type)
        __asm__("FUN_08fd90bc");

private:
    CDiagWrapperImpl *m_impl;
};

#endif
