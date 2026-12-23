#ifndef CHBNETBLOCKINFORMATIONINTERFACE_H
#define CHBNETBLOCKINFORMATIONINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

class CHBNodePositionAddress {
public:
    CHBNodePositionAddress &operator=(const CHBNodePositionAddress &other) __asm__("FUN_08de90d8");

private:
    unsigned short m_0[2];
};

class CHBNetBlockVersion {
public:
    CHBNetBlockVersion &operator=(const CHBNetBlockVersion &other) __asm__("FUN_08de9128");

private:
    int m_0[2];
};

struct CHBNetBlockInformationAttributes {
    const unsigned char &nodeCount() const { return m_nodeCount; }
    const int &networkState() const { return m_networkState; }
    const CHBNodePositionAddress &ownAddress() const { return m_ownAddress; }
    const CHBNetBlockVersion &version() const { return m_version; }
    const int &configuration() const { return m_configuration; }

    unsigned char m_nodeCount;
    int m_networkState;
    CHBNodePositionAddress m_ownAddress;
    CHBNetBlockVersion m_version;
    int m_configuration;
};

struct CHBNetBlockInformationResponse {
    const int &result() const { return m_result; }
    const unsigned short &functionId() const { return m_functionId; }
    const unsigned char &position() const { return m_position; }
    const int &type() const { return m_type; }
    const CHBStream &information() const { return m_information; }

    int m_result;
    unsigned short m_functionId;
    unsigned char m_position;
    int m_type;
    CHBStream m_information;
};

struct CHBNetBlockInformationData : public CHBNetBlockInformationAttributes, public CHBNetBlockInformationResponse {
};

struct CHBNetBlockInformationStubMessage : public CHBStubMessage {
    CHBNetBlockInformationData &data() { return m_data; }

    CHBNetBlockInformationData m_data;
};

class CHBNetBlockInformationStub : public CHBStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_08de9ae0");

private:
    CHBNetBlockInformationStubMessage *createMessage(CHBStubClient &client) __asm__("FUN_08de99d0");
    const unsigned char &nodeCount() const { return m_attributes.m_nodeCount; }
    const int &networkState() const { return m_attributes.m_networkState; }
    const CHBNodePositionAddress &ownAddress() const { return m_attributes.m_ownAddress; }
    const CHBNetBlockVersion &version() const { return m_attributes.m_version; }
    const int &configuration() const { return m_attributes.m_configuration; }

    CHBNetBlockInformationAttributes m_attributes;
    int m_nodeCountState;
    int m_networkStateState;
    int m_ownAddressState;
    int m_versionState;
    int m_configurationState;
};

struct CHBNetBlockInformationMessage : public CHBInterfaceMessage {
    const CHBNetBlockInformationData &data() const { return m_data; }

    CHBNetBlockInformationData m_data;
};

struct CHBNetBlockInformationRequestData {
    unsigned char m_position;
    int m_type;
};

struct CHBNetBlockInformationRequest : public CHBInterfaceMessage {
    CHBNetBlockInformationRequestData &data() { return m_data; }

    CHBNetBlockInformationRequestData m_data;
};

class CHBNetBlockInformationProxy : public CHBInterfaceProxy {
public:
    int requestInformation(void *listener, const unsigned char &position, const int &type) __asm__("FUN_08dea2dc");
    void handleMessage(const CHBNetBlockInformationMessage &message) __asm__("FUN_08dea56c");

private:
    CHBNetBlockInformationRequest *createRequest(int kind) __asm__("FUN_08dea28c");

    CHBNetBlockInformationAttributes m_attributes;
    int m_states[10];
    CHBNetBlockInformationResponse m_response;
};

#endif
