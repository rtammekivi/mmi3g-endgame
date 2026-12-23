#ifndef CSNCNAVSTUBMESSAGE_H
#define CSNCNAVSTUBMESSAGE_H

#pragma interface

struct SNavStubClient {
    int m_0[2];
    int m_address;
};

class CNavStubClientList {
public:
    SNavStubClient &at(int index) __asm__("FUN_08060c80");

private:
    int m_0[4];
};

class CSNCNavStubBase {
public:
    virtual ~CSNCNavStubBase();
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendAttribute(int client, void *message) __asm__("FUN_0806ed8c");
    void sendError(int client, void *message) __asm__("FUN_0806f2a0");
    void respond(int client, void *message) __asm__("FUN_0806f404");

    int m_4[3];
    CNavStubClientList m_clients;
};

#endif
