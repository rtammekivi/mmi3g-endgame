/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt */

#include "CSGBluetoothMessage.h"

class CSGClient;

class CSGBluetooth {
public:
    int requestSetPasskey(CSGClient *client, const CBTDevice &device, const CHBString &passkey, int trusted)
        __asm__("FUN_08fb2a98");
    int requestAuthenticate(CSGClient *client, const CBTDevice &device, const int &serviceClass, unsigned char instance)
        __asm__("FUN_08fb2c70");
    int requestDisconnect(CSGClient *client, const int &serviceClass, unsigned char instance) __asm__("FUN_08fb2cf4");
    int requestSetAuthentication(CSGClient *client, const CBTDevice &device, int authentication)
        __asm__("FUN_08fb2d5c");
    int requestStartInquiry(CSGClient *client, unsigned char maxResponses, unsigned short length)
        __asm__("FUN_08fb2dcc");
    void requestSetLinkPolicy(const CBTLinkPolicy &policy, const CBTLinkPolicy &defaultPolicy) __asm__("FUN_08fb2f5c");
    int requestSetDeviceName(CSGClient *client, const CBTDevice &device, const CHBString &name) __asm__("FUN_08fb303c");
    int requestAnswerServiceRequest(CSGClient *client, const CBTDevice &device, const int &serviceClass,
                                    unsigned char instance, const int &answer) __asm__("FUN_08fb3108");
    int requestConnectService(CSGClient *client, const CBTDevice &device, const unsigned short &uuid,
                              const int &serviceClass, unsigned char instance) __asm__("FUN_08fb3198");
    int requestDisconnectService(CSGClient *client, const int &serviceClass, unsigned char instance)
        __asm__("FUN_08fb3238");

private:
    void track(unsigned response, int sequence, CSGClient *client) __asm__("FUN_08094130");
    void send(CSGBluetoothRequestMessage *message) __asm__("FUN_08093164");
    CSGBluetoothRequestMessage *createRequest(int kind) __asm__("FUN_08fb29ac");

    char m_0[16];
    int m_sequence;
};

int CSGBluetooth::requestSetPasskey(CSGClient *client, const CBTDevice &device, const CHBString &passkey, int trusted)
{
    track(0x80000002, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(0);
    message->data().setDevice(device);
    message->data().setPasskey(passkey);
    message->data().setTrusted(trusted);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestAuthenticate(CSGClient *client, const CBTDevice &device, const int &serviceClass,
                                      unsigned char instance)
{
    track(0x80000000, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(1);
    message->data().setDevice(device);
    message->data().setServiceClass(serviceClass);
    message->data().setInstance(instance);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestDisconnect(CSGClient *client, const int &serviceClass, unsigned char instance)
{
    track(0x80000003, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(15);
    message->data().setDisconnectClass(serviceClass);
    message->data().setInstance(instance);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestSetAuthentication(CSGClient *client, const CBTDevice &device, int authentication)
{
    track(0x80000007, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(2);
    message->data().setDevice(device);
    message->data().setAuthentication(authentication);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestStartInquiry(CSGClient *client, const unsigned char maxResponses, const unsigned short length)
{
    track(0x80000001, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(3);
    message->data().setMaxResponses(maxResponses);
    message->data().setLength(length);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

void CSGBluetooth::requestSetLinkPolicy(const CBTLinkPolicy &policy, const CBTLinkPolicy &defaultPolicy)
{
    CSGBluetoothRequestMessage *message = createRequest(9);
    message->data().setLinkPolicy(policy);
    message->data().setDefaultLinkPolicy(defaultPolicy);
    send(message);
}

int CSGBluetooth::requestSetDeviceName(CSGClient *client, const CBTDevice &device, const CHBString &name)
{
    track(0x8000000a, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(18);
    message->data().setDevice(device);
    message->data().setName(name);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestAnswerServiceRequest(CSGClient *client, const CBTDevice &device, const int &serviceClass,
                                              unsigned char instance, const int &answer)
{
    track(0x8000000c, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(19);
    message->data().setAnswerDevice(device);
    message->data().setAnswerClass(serviceClass);
    message->data().setAnswerInstance(instance);
    message->data().setAnswer(answer);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestConnectService(CSGClient *client, const CBTDevice &device, const unsigned short &uuid,
                                        const int &serviceClass, const unsigned char instance)
{
    track(0x8000000d, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(20);
    message->data().setDevice(device);
    message->data().setUuid(uuid);
    message->data().setServiceClass(serviceClass);
    message->data().setInstance(instance);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}

int CSGBluetooth::requestDisconnectService(CSGClient *client, const int &serviceClass, unsigned char instance)
{
    track(0x8000000e, ++m_sequence, client);
    CSGBluetoothRequestMessage *message = createRequest(21);
    message->data().setDisconnectClass(serviceClass);
    message->data().setInstance(instance);
    message->setSequence(m_sequence);
    send(message);
    return m_sequence;
}
