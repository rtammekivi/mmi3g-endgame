#ifndef CNDRSERVICEIMPL_H
#define CNDRSERVICEIMPL_H

#pragma interface

#include "CHBList.h"
#include "CNdrMessage.h"

struct CHBProcess {
    int m_0[2];
};

struct CNdrStubClient {
    int m_0[2];
    CHBProcess m_process;
};

struct CNdrStubClientList {
    CNdrStubClient &at(int i) __asm__("FUN_08060c80");
    char m_0[92];
};

class CNdrStubMessage {
public:
    enum { Response = 0x200 };

    CNdrStubMessage(const CHBProcess &process, int type, unsigned id);

    char m_0[56];
    CNdrMessage m_message;
};

class CNdrServiceStub {
public:
    CNdrServiceStub();
    virtual ~CNdrServiceStub();
    virtual void onMessage(void *message);
    virtual int interfaceVersion();
    virtual void requestStatus();
    virtual void requestSetNotification(const int &id, const CHBString &client);
    virtual void requestRemoveNotification(const int &id, const CHBString &client);
    virtual void sendMessage(const CNdrMessage &message) __asm__("FUN_08542918");

protected:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendResponse(int client, CNdrStubMessage *message) __asm__("FUN_0806f404");

    char m_4[12];
    CNdrStubClientList m_clients;
};

class CNdrServiceClient {
public:
    CNdrServiceClient(const CHBString &name);
    virtual ~CNdrServiceClient();
    const CHBString &name() const __asm__("FUN_08541514");
    int findNotification(int id) const __asm__("FUN_08541564");
    void sendMessage(const CNdrMessage &message) __asm__("FUN_08541584");
    int notificationCount() const __asm__("FUN_0854159c");
    int notificationAt(int index) const __asm__("FUN_08541848");
    void addNotification(int id) __asm__("FUN_08541cb8");
    void removeNotification(int id) __asm__("FUN_08541b30");

private:
    void *m_proxy;
    CHBString m_name;
    int m_notifications[4];
};

class CNdrServiceClientList {
public:
    CNdrServiceClientList();
    ~CNdrServiceClientList();
    int count() const { return m_count; }
    CNdrServiceClient *&at(int index) __asm__("FUN_0805f3e4");
    CNdrServiceClient *client(int index) { return at(index); }
    void append(CNdrServiceClient *client) { appendItem(client); }
    void remove(CNdrServiceClient *client) { removeItem(client); }

private:
    void appendItem(CNdrServiceClient *const &client) __asm__("FUN_0805f580");
    void removeItem(CNdrServiceClient *const &client) __asm__("FUN_0807bf28");

    int m_count;
    int m_capacity;
    CNdrServiceClient **m_data;
    CNdrServiceClient *m_default;
};

class CNdrServiceImpl : public CNdrServiceStub {
public:
    CNdrServiceImpl();
    virtual ~CNdrServiceImpl();
    virtual void requestSetNotification(const int &id, const CHBString &client) __asm__("FUN_08541cf0");
    virtual void requestRemoveNotification(const int &id, const CHBString &client) __asm__("FUN_08541b6c");
    bool connect() __asm__("FUN_08541464");
    void dispatch(const CNdrMessage &message) __asm__("FUN_085418d0");
    void restoreNotifications() __asm__("FUN_0854193c");

private:
    void registerInstance() __asm__("FUN_08541410");
    CNdrServiceClient *findServiceClient(const CHBString &name) __asm__("FUN_08541864");

    CNdrServiceClientList m_serviceClients;
    CNdrChannel *m_channel;
};

#endif
