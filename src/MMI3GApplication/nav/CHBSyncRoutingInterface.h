#ifndef CHBSYNCROUTINGINTERFACE_H
#define CHBSYNCROUTINGINTERFACE_H

#pragma interface

#include "CHBNetServiceInterfaces.h"

struct CHBSyncRoutingAttributes {
    unsigned char m_availableChannels;
    unsigned char m_boundary;
};

struct CHBSyncRoutingData {
    CHBSyncRoutingData();
    CHBSyncRoutingData(const CHBSyncRoutingData &other);

    const unsigned char &availableChannels() const { return m_attributes.m_availableChannels; }
    const unsigned char &boundary() const { return m_attributes.m_boundary; }
    const CHBString &handle() const { return m_handle; }
    const CHBString &source() const { return m_source; }
    const int &result() const { return m_result; }
    const CHBStream &delay() const { return m_delay; }
    const CHBStream &channels() const { return m_channels; }
    const unsigned char &start() const { return m_start; }
    const CHBStream &table() const { return m_table; }
    const unsigned char &count() const { return m_count; }

    CHBSyncRoutingAttributes m_attributes;
    CHBString m_handle;
    CHBString m_source;
    int m_result;
    CHBStream m_delay;
    CHBStream m_channels;
    unsigned char m_start;
    CHBStream m_table;
    unsigned char m_count;
};

struct CHBAllocationRange {
    CHBAllocationRange() {}
    CHBAllocationRange(unsigned char start, unsigned char length) : m_start(start), m_length(length) {}
    CHBAllocationRange &operator=(const CHBAllocationRange &other)
    {
        m_start = other.m_start;
        m_length = other.m_length;
        return *this;
    }

    unsigned char m_start;
    unsigned char m_length;
};

struct CHBSyncRoutingRequestData {
    CHBString m_handle;
    CHBStream m_channels;
    CHBStream m_format;
    CHBAllocationRange m_range;
};

struct CHBSyncRoutingStubMessage : public CHBStubMessage {
    CHBSyncRoutingStubMessage(const CHBProcess &receiver, int type, unsigned id);
    static void *operator new(unsigned size) __asm__("FUN_0807e738");
    CHBSyncRoutingData &data() { return m_data; }

    CHBSyncRoutingData m_data;
};

class CHBSyncRoutingStub : public CHBStub {
public:
    void responseInitResource(const CHBString &handle, const CHBString &source, const int &result,
                              const CHBStream &delay, const CHBStream &channels) __asm__("FUN_08de75e8");
    void responseDeinitResource(const CHBString &handle, const int &result, const CHBStream &channels)
        __asm__("FUN_08de7524");
    void sendAttribute(unsigned id) __asm__("FUN_08de76c4");

private:
    CHBSyncRoutingStubMessage *createMessage(CHBStubClient &client) __asm__("FUN_08de73a0");
    const unsigned char &availableChannels() const { return m_attributes.m_availableChannels; }
    const unsigned char &boundary() const { return m_attributes.m_boundary; }

    CHBSyncRoutingAttributes m_attributes;
    int m_availableChannelsState;
    int m_boundaryState;
};

struct CHBSyncRoutingMessage : public CHBInterfaceMessage {
    const CHBSyncRoutingData &data() const { return m_data; }

    CHBSyncRoutingData m_data;
};

struct CHBSyncRoutingRequest : public CHBInterfaceMessage {
    CHBSyncRoutingRequestData &data() { return m_data; }

    CHBSyncRoutingRequestData m_data;
};

class CHBSyncRoutingProxy : public CHBInterfaceProxy {
public:
    int requestInitResource(void *listener, const CHBString &handle, const CHBStream &channels,
                            const CHBStream &format) __asm__("FUN_08de7cac");
    int requestAllocationTable(void *listener, unsigned char start, unsigned char length) __asm__("FUN_08de7d90");
    void handleMessage(const CHBSyncRoutingMessage &message) __asm__("FUN_08de8060");

private:
    CHBSyncRoutingRequest *createRequest(int kind) __asm__("FUN_08de7c5c");

    CHBSyncRoutingAttributes m_attributes;
    int m_states[10];
    CHBString m_handle;
    CHBString m_source;
    int m_result;
    CHBStream m_delay;
    CHBStream m_channels;
    unsigned char m_start;
    CHBStream m_table;
    unsigned char m_count;
};

#endif
