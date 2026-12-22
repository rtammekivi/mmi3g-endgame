#ifndef CHBSTUB_H
#define CHBSTUB_H

#pragma interface

struct CHBProcess {
    int m_0[2];
};

struct CHBStubClient {
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CHBStubClientList {
    CHBStubClient &at(int i) __asm__("FUN_08060c80");
    char m_0[36];
};

struct CHBStubMessage {
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected };
    char m_0[56];
};

class CHBStub {
public:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendAttribute(int client, CHBStubMessage *msg) __asm__("FUN_0806ed8c");
    void sendResponse(int client, CHBStubMessage *msg) __asm__("FUN_0806f404");
    void sendErrorMessage(int client, CHBStubMessage *msg) __asm__("FUN_0806f2a0");

protected:
    char m_0[16];
    CHBStubClientList m_clients;
    char m_52[56];
};

#endif
