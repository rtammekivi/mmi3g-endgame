#ifndef CGNAVSTUBBASE_H
#define CGNAVSTUBBASE_H

#pragma interface

#include "CHBStub.h"

class CGNavStubBase {
public:
    CGNavStubBase(const char *name, int attributeCount);
    virtual ~CGNavStubBase();
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendAttribute(int client, CHBStubMessage *msg) __asm__("FUN_0806ed8c");
    void sendResponse(int client, CHBStubMessage *msg) __asm__("FUN_0806f404");
    void sendErrorMessage(int client, CHBStubMessage *msg) __asm__("FUN_0806f2a0");

protected:
    int m_4[3];
    CHBStubClientList m_clients;
    char m_52[56];
};

#endif
