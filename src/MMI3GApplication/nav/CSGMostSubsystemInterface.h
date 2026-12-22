#ifndef CSGMOSTSUBSYSTEMINTERFACE_H
#define CSGMOSTSUBSYSTEMINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

struct CSGMostSubsystemData {
    const int &networkState() const { return m_networkState; }

    int m_networkState;
};

struct CSGMostSubsystemMessage : public CHBInterfaceMessage {
    const CSGMostSubsystemData &data() const { return m_data; }

    CSGMostSubsystemData m_data;
};

class CSGMostSubsystemProxy : public CHBInterfaceProxy {
public:
    void handleMessage(const CSGMostSubsystemMessage &message) __asm__("FUN_08dd3e1c");

private:
    int m_networkState;
};

#endif
