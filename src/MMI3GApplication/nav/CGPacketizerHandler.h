#ifndef CGPACKETIZERHANDLER_H
#define CGPACKETIZERHANDLER_H

#pragma interface

#include "CGPacketizerConnection.h"

template <> CGPacketizerConnection &CHBList<CGPacketizerConnection>::operator[](int i);
template <> void CHBList<CGPacketizerConnection>::append(const CGPacketizerConnection &value);

class CGPacketizerConnectionList : public CHBList<CGPacketizerConnection> {
public:
    int find(const CGPacketizerConnection &connection) const __asm__("FUN_08de0540");
};

class CGPacketizerHandler {
public:
    virtual ~CGPacketizerHandler();

    void initialize(CHBNetServiceWrapper *netService, const CHBMOSTServiceAddressList &services) __asm__("FUN_08de064c");
    void checkForPacketizerActions(int index, const CHBMostOutMessage *message) __asm__("FUN_08de073c");
    void processEvent(const CHBServiceStatusEvent &event) __asm__("FUN_08de0968");
    void processLogDevMessage(CHBMostMessageEvent &event, unsigned short contextId) __asm__("FUN_08de0c90");
    void processExternalMostMessage(const CHBMostOutMessage &message) __asm__("FUN_08de0e38");

private:
    CGPacketizerConnectionList m_connections;
    int m_busyCount;
    CHBNetServiceWrapper *m_netService;
    CHBMOSTServiceAddressList *m_registry;
};

#endif
