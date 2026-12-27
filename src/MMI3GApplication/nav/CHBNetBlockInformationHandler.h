#ifndef CHBNETBLOCKINFORMATIONHANDLER_H
#define CHBNETBLOCKINFORMATIONHANDLER_H

#pragma interface

#include "CHBMOSTSubsystem.h"

class CHBNetServiceWrapper {
public:
    unsigned nodePosition() __asm__("FUN_08ddec88");
    void sendMessage(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                    unsigned short functionId, unsigned char opType, unsigned short size, const unsigned char *data)
        __asm__("FUN_08dde974");
    void sendMessage(unsigned short deviceId, unsigned char fblockId, unsigned char instanceId,
                    unsigned short functionId, unsigned char opType, const CHBMessageStream &data)
    {
        sendMessage(deviceId, fblockId, instanceId, functionId, opType, data.m_size, streamBytes(&data));
    }
};

struct CHBNetBlockKey {
    unsigned char position;
    unsigned short functionId;
};

struct CHBNetBlockRequest {
    static int isSame(int a, int b) { return a == b; }
    int matches(const unsigned char &functionId, const unsigned char &instanceId, const unsigned short &length,
                const CHBMessageStream &content) const
    {
        return functionId == key.functionId && isSame(instanceId, key.position) && length != 0 &&
               *streamBytes(&data) == *streamBytes(&content);
    }

    CHBNetBlockRequest(int position, int functionId, CHBMessageStream data, CHBTimer *timer, int token);

    CHBNetBlockKey key;
    CHBMessageStream data;
    unsigned char retries;
    CHBTimer *timer;
    int token;
};

template <> CHBNetBlockRequest &CHBList<CHBNetBlockRequest>::operator[](int index) __asm__("FUN_08dd7bc8");
template <> void CHBList<CHBNetBlockRequest>::remove(int first, int last) __asm__("FUN_08dd7d18");
template <> void CHBList<CHBNetBlockRequest>::append(const CHBNetBlockRequest &request) __asm__("FUN_08dd86f4");

struct CHBMprcEvent {
    CHBMprcEvent();
    ~CHBMprcEvent();

    unsigned short deviceId;
    int position;
};

class CHBNetBlockInformationStub {
public:
    virtual ~CHBNetBlockInformationStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateMaxPosition(int position);
    virtual void vf14();
    virtual void vf18();
    virtual void updateMprc(const CHBMprcEvent &event);
    virtual void updateSbc(const int &channels);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void responseDeviceInfo(const int &result, const unsigned short &deviceId, const unsigned char &instanceId,
                                    const int &position, const CHBMessageStream &data);
    int createToken() __asm__("FUN_0806fb00");
    void selectToken(int token) __asm__("FUN_0806f7f0");

private:
    friend class CHBMOSTInformation;
    int m_4[26];
    unsigned char m_maxPosition;
    int m_112[44];
    int m_netState;
};

class CHBMOSTInformation {
public:
    CHBNetBlockInformationStub *stub() { return &m_stub; }
    unsigned char maxPosition() const { return m_stub.m_maxPosition; }
    int accepts(const CHBNetBlockKey &key) const;
    int netState() const { return m_stub.m_netState; }

private:
    int m_0[117];
    CHBNetBlockInformationStub m_stub;
};

class CHBMostEventListener {
public:
    virtual ~CHBMostEventListener();

private:
    int m_4[3];
};

class CHBNetBlockInformationHandler : public CHBMostEventListener, public CHBTimerListener {
public:
    void processEvent(const CHBMostChipEvent &event) __asm__("FUN_08dd791c");
    int findRequest(const CHBMostChipMessage &message) __asm__("FUN_08dd7c00");
    void resetNetblockRequest(CHBNetBlockRequest &request) __asm__("FUN_08dd7d90");
    unsigned char maxPosition() const;
    void sendErrorResponse(CHBNetBlockRequest &request) __asm__("FUN_08dd7e74");
    void requestNetBlockInformation(CHBNetBlockRequest &request) __asm__("FUN_08dd7f44");
    void processEvent(CHBTimerEvent &event) __asm__("FUN_08dd8070");
    void processDeviceInfoResult(const CHBMostChipMessage &message) __asm__("FUN_08dd8144");
    void processNetBlockMessage(const CHBMostChipMessage &message) __asm__("FUN_08dd82d8");
    void getDeviceInfo(int position, int instanceId) __asm__("FUN_08dd8710");

private:
    CHBMOSTInformation *m_information;
    CHBNetServiceWrapper *m_netService;
    CHBList<CHBNetBlockRequest> m_requests;
};

#endif
