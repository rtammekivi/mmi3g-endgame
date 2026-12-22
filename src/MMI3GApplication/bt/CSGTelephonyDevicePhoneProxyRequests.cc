/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBRequestProxy.h"
#include "CHBString.h"

class CPhoneNumberList {
public:
    CPhoneNumberList &operator=(const CPhoneNumberList &other) __asm__("FUN_084d8804");

private:
    int m_0[5];
};

struct CSGTelephonyDevicePhoneRequestData {
    int m_action;
    CHBString m_code;
    char m_8[16];
    int m_condition;
    CPhoneNumberList m_numbers;
    int m_mode;
    CHBString m_password;
    int m_class;
    CHBString m_number;
    int m_numberType;
    int m_time;
    int m_supplementaryAction;
    CHBString m_supplementaryText;
    char m_80[12];
    CHBString m_productionData;
};

struct CSGTelephonyDevicePhoneRequestMessage : public CHBRequestMessage {
    CSGTelephonyDevicePhoneRequestData &data() { return m_data; }

    CSGTelephonyDevicePhoneRequestData m_data;
};

class CSGTelephonyDevicePhoneProxyRequests : public CHBRequestProxy {
public:
    int request02(const void *owner, const int &action, const CHBString &code) __asm__("FUN_084d7ac0");
    int request17(const void *owner, const int &action, const CHBString &text) __asm__("FUN_084d7dd4");
    int request22(const void *owner, const CHBString &data) __asm__("FUN_084d7ebc");
    int request13(const void *owner, const int &condition, const int &serviceClass, const CHBString &number,
                  int numberType, const CPhoneNumberList &numbers, int time) __asm__("FUN_084d8844");
    int request0f(const void *owner, const int &condition, const int &mode, const CHBString &password,
                  const CPhoneNumberList &numbers) __asm__("FUN_084d88d4");

private:
    CSGTelephonyDevicePhoneRequestMessage *createMessage(int kind) __asm__("FUN_084d79dc");
};

int CSGTelephonyDevicePhoneProxyRequests::request02(const void *owner, const int &action, const CHBString &code)
{
    attach(0x80000002, ++m_sequence, owner);
    CSGTelephonyDevicePhoneRequestMessage *message = createMessage(2);
    message->m_data.m_action = action;
    message->m_data.m_code = code;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGTelephonyDevicePhoneProxyRequests::request17(const void *owner, const int &action, const CHBString &text)
{
    attach(0x80000017, ++m_sequence, owner);
    CSGTelephonyDevicePhoneRequestMessage *message = createMessage(17);
    message->data().m_supplementaryAction = action;
    message->data().m_supplementaryText = text;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGTelephonyDevicePhoneProxyRequests::request22(const void *owner, const CHBString &data)
{
    attach(0x80000022, ++m_sequence, owner);
    CSGTelephonyDevicePhoneRequestMessage *message = createMessage(25);
    message->data().m_productionData = data;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGTelephonyDevicePhoneProxyRequests::request13(const void *owner, const int &condition,
                                                    const int &serviceClass, const CHBString &number, int numberType,
                                                    const CPhoneNumberList &numbers, int time)
{
    attach(0x80000013, ++m_sequence, owner);
    CSGTelephonyDevicePhoneRequestMessage *message = createMessage(15);
    message->data().m_condition = condition;
    message->data().m_class = serviceClass;
    message->data().m_number = number;
    message->data().m_numberType = numberType;
    message->data().m_numbers = numbers;
    message->data().m_time = time;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGTelephonyDevicePhoneProxyRequests::request0f(const void *owner, const int &condition, const int &mode,
                                                    const CHBString &password, const CPhoneNumberList &numbers)
{
    attach(0x8000000f, ++m_sequence, owner);
    CSGTelephonyDevicePhoneRequestMessage *message = createMessage(13);
    message->data().m_condition = condition;
    message->data().m_mode = mode;
    message->data().m_password = password;
    message->data().m_numbers = numbers;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
