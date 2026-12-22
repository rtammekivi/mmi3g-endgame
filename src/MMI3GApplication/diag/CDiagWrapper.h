#ifndef CDIAGWRAPPER_H
#define CDIAGWRAPPER_H

#pragma interface

typedef __SIZE_TYPE__ size_t;

void *operator new(size_t size) throw();
void diagLog(const char *text) __asm__("FUN_08fd46fc");

class CDiagKey {
public:
    CDiagKey(int command, int scope, int id, unsigned char type);
    CDiagKey &operator=(const CDiagKey &other) __asm__("FUN_08fd71c6");
    int operator<(const CDiagKey &other) const __asm__("FUN_08fd71f2");

private:
    int m_command;
    int m_scope;
    int m_id;
    unsigned char m_type;
};

class CDiagClient {
public:
    virtual ~CDiagClient();
    virtual void onState(int state);
    virtual void onRequest(int command, int scope, int data, int type);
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
    CDiagHandler(short type, void *context);
    ~CDiagHandler();

private:
    short m_type;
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
    virtual void sendRequest(int type, int command, int scope, int id, int data, int result);
    virtual int sendReply(int command, int scope, int id, int type, int data, int result);
};

class CDiagWrapperImpl {
public:
    CDiagClient *nextClient(CDiagClientList *clients, int type, int first, int *more) __asm__("FUN_08fd757c");
    void setHandler(int id, void *context, short type) __asm__("FUN_08fd80f8");
    int receive(int command, int scope, int id, unsigned char type, int data, int size, int isDenied)
        __asm__("FUN_08fd837c");
    int registerClient(int command, int scope, int id, unsigned char type, CDiagClient *client, int unique)
        __asm__("FUN_08fd87d4");
    int unregisterClient(int command, int scope, int id, int data, CDiagClient *client, int keep, int confirm)
        __asm__("FUN_08fd8de8");
    int sendReply(int command, int scope, int id, int type, int data, int result) __asm__("FUN_08fd7274");
    int notify(int command, int scope, int id, short type) __asm__("FUN_08fd89c0");

private:
    CDiagTransport *m_transport;
    int m_4[7];
    CDiagHandlerMap m_handlers;
    CDiagClientMap m_clients;
    unsigned short m_next;
};

class CDiagWrapper {
public:
    int receive(int command, int scope, int id, unsigned char type, int data, int size, int isDenied)
        __asm__("FUN_08fd84b4");
    int notify(int command, int scope, int id, short type) __asm__("FUN_08fd8a38");

private:
    CDiagWrapperImpl *m_impl;
};

#endif
