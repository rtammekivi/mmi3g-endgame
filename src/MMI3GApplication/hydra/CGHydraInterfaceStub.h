#ifndef CGHYDRAINTERFACESTUB_H
#define CGHYDRAINTERFACESTUB_H

#pragma interface

#include "CGHydraInterface.h"

struct CHBStubClient {
    int m_0[2];
    int m_address;
};

struct CHBStubClientList {
    CHBStubClient &operator[](int index) __asm__("FUN_08060bb0");

    int m_0[9];
};

class CHBStubBase {
public:
    CHBStubBase(const char *name, int version);
    virtual ~CHBStubBase();

protected:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void respond(int client, CGHydraMessage *message) __asm__("FUN_0806f404");

    char m_4[12];
    CHBStubClientList m_clients;
};

class CGHydraInterfaceStub : public CHBStubBase {
public:
    CGHydraInterfaceStub();
    void responseSetPreferredScale(const int &requestId, const int &value) __asm__("FUN_08c8840c");
    void responseGetPosition(const int &requestId, const SGMatchedPosition &position) __asm__("FUN_08c884ac");
    void responseGetElementHandles(const int &requestId, const CHBList<SGElementHandle> &handles) __asm__("FUN_08c885b0");
    void responseGetElementIds(const int &requestId, const CHBList<int> &ids) __asm__("FUN_08c88658");
    void responseSetPositionUpdateFrequency(const int &requestId, const int &value) __asm__("FUN_08c88700");
    void responseFreeContainer(const int &requestId, const CHBList<SGSingleContainer> &containers) __asm__("FUN_08c8879c");
    void responseGetSingleContainer(const int &requestId, const SGSingleContainer &container) __asm__("FUN_08c88844");
    void responseGetContainersInArea(const int &requestId, const CHBList<SGContainerElement> &containers) __asm__("FUN_08c888ec");
    void responseGetExtendedElementInformation(const int &requestId, const CHBList<SGElementText> &texts) __asm__("FUN_08c88be8");
    void responseText(const int &a, const CHBString &text, const int &b) __asm__("FUN_08c88994");
};

#endif
