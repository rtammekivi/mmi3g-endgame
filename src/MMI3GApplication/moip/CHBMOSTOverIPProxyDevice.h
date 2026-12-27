#ifndef CHBMOSTOVERIPPROXYDEVICE_H
#define CHBMOSTOVERIPPROXYDEVICE_H

#pragma interface

#include "CGPacketizerConnection.h"
#include "CHBNetworkMasterShadow.h"
#include "CHBMostOverIPEventSerializer.h"

enum { INTERNAL_DEVICE_ID = 0xd00f, INVALID_CONTEXT_ID = 0x7fff };

struct CMoipMessageEvent {
    int m_0[6];
    unsigned short contextId;
    int m_28[3];
    CHBMostOutMessage message;
};

class CMoipMessageHeader {
public:
    unsigned short deviceId() const { return m_deviceLow | m_deviceHigh << 8; }
    void setDeviceId(unsigned short deviceId)
    {
        m_deviceHigh = deviceId >> 8;
        m_deviceLow = deviceId;
    }
    const unsigned char &fblock() const { return m_fblockId; }
    const unsigned char &instance() const { return m_instanceId; }

    unsigned char m_deviceHigh;
    unsigned char m_deviceLow;
    unsigned char m_fblockId;
    unsigned char m_instanceId;
};

CHBMostMessageEvent *createMessageEvent(const CMoipMessageHeader &message) __asm__("FUN_08065548");

class CMoipFunctionBlock {
public:
    CMoipFunctionBlock(int fblockId, int instanceId, void *client, void *control, void *reserved);
    virtual ~CMoipFunctionBlock();
    virtual void changeInstanceId(unsigned char instanceId) __asm__("FUN_0808f7f8");

    const unsigned char &fblockId() const { return m_fblockId; }
    const unsigned char &instanceId() const { return m_instanceId; }

private:
    unsigned char m_fblockId;
    unsigned char m_instanceId;
    int m_8[44];
};

class CHBMOSTOverIPProxyDevice : public CMoipFunctionBlock {
public:
    CHBMOSTOverIPProxyDevice(int fblockId, int instanceId, void *client, void *control);
    virtual ~CHBMOSTOverIPProxyDevice();
    virtual void changeInstanceId(unsigned char instanceId) __asm__("FUN_08df2ee0");
    virtual void processMOSTMessage(const CMoipMessageEvent &event) __asm__("FUN_08df30ac");

    int sendMOSTMessageToClients(CMoipMessageHeader &message) __asm__("FUN_08df321c");

private:
    CHBMostOverIPEventSerializer *m_serializer;
    CHBContextIdList m_clients;
};

class CHBMOSTOverIPProxyLogDev {
public:
    virtual ~CHBMOSTOverIPProxyLogDev();
    virtual void processMOSTMessage(const CMoipMessageEvent &event) __asm__("FUN_08df2ce4");

    int sendMOSTMessageToClient(CMoipMessageHeader &message) __asm__("FUN_08df2d68");

private:
    int isOpen() const;

    unsigned char m_fblockId;
    unsigned short m_contextId;
    int m_8[14];
    unsigned char m_instanceId;
    int m_68[6];
    CHBMostOverIPEventSerializer *m_serializer;
};

#endif
