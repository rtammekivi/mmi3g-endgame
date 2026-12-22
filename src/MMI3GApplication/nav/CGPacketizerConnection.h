#ifndef CGPACKETIZERCONNECTION_H
#define CGPACKETIZERCONNECTION_H

#pragma interface

#include "CHBNetServiceWrapperEvents.h"
#include "MOSTMessage.h"

typedef CHBList<CHBMostOutMessage *> CHBMostMessageList;

template <> CHBList<CHBMostOutMessage *>::CHBList(int capacity);
template <> CHBMostOutMessage *&CHBList<CHBMostOutMessage *>::operator[](int i);
template <> void CHBList<CHBMostOutMessage *>::append(CHBMostOutMessage *const &value);
template <> void CHBList<CHBMostOutMessage *>::insert(int index, int n, CHBMostOutMessage *const *values);
template <> void CHBList<CHBMostOutMessage *>::remove(int first, int last);
template <> void CHBList<CHBMostOutMessage *>::resize(int n, CHBMostOutMessage *const &fill);

class CHBMostMessageEvent {
public:
    static CHBMostMessageEvent *create() __asm__("FUN_0808cfd8");
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");

    unsigned short senderId() const { return m_senderId; }

    int m_0[6];
    unsigned short m_senderId;
    int m_28[3];
    CHBMostOutMessage message;
};

class CGPacketizerConnection {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_CONNECTION_REQUESTED,
        STATE_PRE_CONNECTED,
        STATE_CONNECTED,
        STATE_CONNECTION_BUSY = 6
    };

    CGPacketizerConnection();
    CGPacketizerConnection(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                           unsigned short functionId, unsigned char opType, unsigned short contextId);
    virtual ~CGPacketizerConnection();

    int state() const { return m_state; }
    int isConnected() const { return m_state != STATE_DISCONNECTED; }
    const unsigned short &deviceId() const { return m_deviceId; }
    const unsigned char &fblockId() const { return m_fblockId; }
    const unsigned char &instanceId() const { return m_instanceId; }
    const unsigned short &functionId() const { return m_functionId; }
    const unsigned char &opType() const { return m_opType; }
    const unsigned short &contextId() const { return m_contextId; }
    unsigned short fblockKey() const { return m_instanceId | m_fblockId << 8; }
    int operator==(const CGPacketizerConnection &other) const
    {
        return other.m_fblockId == m_fblockId && other.m_instanceId == m_instanceId;
    }
    CHBMostMessageList &pendingMessages() { return m_pendingMessages; }

    void setDevID(unsigned short deviceId) __asm__("FUN_08de1490");
    void addMessage(const CHBMostOutMessage &message) __asm__("FUN_08de1660");
    void removeBlockedMessages() __asm__("FUN_08de15c0");
    void requeueBlockedMessages() __asm__("FUN_08de16c4");
    void blockFirstMessage() __asm__("FUN_08de1758");
    void setState(int state) __asm__("FUN_08de1864");

private:
    void informController(int status) __asm__("FUN_08de17a4");

    int m_state;
    unsigned short m_deviceId;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    unsigned short m_functionId;
    unsigned char m_opType;
    unsigned short m_contextId;
    CHBMostMessageList m_pendingMessages;
    CHBMostMessageList m_blockedMessages;
};

#endif
