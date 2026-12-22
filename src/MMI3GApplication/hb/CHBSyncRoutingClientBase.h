#pragma interface

#include "CHBClientBase.h"

class CHBString {
    const char *m_p;
};

class CHBStream {
    int m_0[6];
};

class CHBClient_08de84b8;

class CHBSyncRoutingClientBaseBroker {
public:
    static CHBSyncRoutingClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08de7b74");
    void detach(CHBClient_08de84b8 *client) __asm__("FUN_08de7c44");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08de7bd4");
    void request(int id, CHBClient_08de84b8 *client) __asm__("FUN_08de7c1c");
    void cancel(int id, CHBClient_08de84b8 *client) __asm__("FUN_08de7c30");

    int m_0[25];
    unsigned char m_availableChannels;
    unsigned char m_boundary;
    int m_availableChannelsState;
    int m_boundaryState;
    int m_handleState;
    int m_resultState;
    int m_delayState;
    int m_startState;
    int m_tableState;
    int m_sourceState;
    int m_countState;
    int m_channelsState;
    CHBString m_handle;
    CHBString m_source;
    int m_result;
    CHBStream m_delay;
    CHBStream m_channels;
    unsigned char m_start;
    CHBStream m_table;
    unsigned char m_count;
};

class CHBClient_08de84b8 {
public:
    CHBClient_08de84b8();
    virtual ~CHBClient_08de84b8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBSyncRoutingClientBase : public CHBClient_08de84b8, public CHBListener_093d4d2c {
public:
    CHBSyncRoutingClientBase(void *context);
    virtual ~CHBSyncRoutingClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08de6ee8");
    virtual void availableChannelsChanged(const unsigned char &count, const int &state) __asm__("FUN_08de6dd4");
    virtual void boundaryChanged(const unsigned char &boundary, const int &state) __asm__("FUN_08de6de8");
    virtual void requestInitResourceFailed(int error) __asm__("FUN_08de6dfc");
    virtual void requestDeinitResourceFailed(int error) __asm__("FUN_08de6e10");
    virtual void requestAllocationTableFailed(int error) __asm__("FUN_08de6e24");
    virtual void requestChannelCountFailed(int error) __asm__("FUN_08de6e38");
    virtual void responseInitResource(const CHBString &handle, const CHBString &source, const int &result, const CHBStream &delay, const CHBStream &channels) __asm__("FUN_08de6e4c");
    virtual void responseDeinitResource(const CHBString &handle, const int &result, const CHBStream &channels) __asm__("FUN_08de6e60");
    virtual void responseAllocationTable(unsigned char start, const CHBStream &table) __asm__("FUN_08de6e74");
    virtual void responseChannelCount(unsigned char count) __asm__("FUN_08de6e88");
    virtual void responseFailed(int code) __asm__("FUN_08de6e9c");
    virtual void notify1() __asm__("FUN_08de6ebc");
    virtual void notify2() __asm__("FUN_08de6ed8");

    void request(int id, bool start) __asm__("FUN_08de6d8c");

private:
    CHBSyncRoutingClientBaseBroker *m_broker;
    int m_24;
};
