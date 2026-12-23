/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 _ZN17CHBMhpMessageDataC1ERK17CHBMostOutMessage=0x08dda9f8 _ZN17CHBMhpMessageDataD1Ev=0x08ddaa0c _ZdlPv=0x0807e414 */
#include "CHBNetServiceWrapperEvents.h"

class CHBMhpMessageData {
public:
    CHBMhpMessageData(const CHBMostOutMessage &message);
    ~CHBMhpMessageData();

private:
    int m_0[11];
};

class CHBNetServiceEvent {
public:
    virtual ~CHBNetServiceEvent();
    virtual void vf08();
    virtual void send();

private:
    int m_4[4];
};

class CHBMhpMessageEvent : public CHBNetServiceEvent {
public:
    static CHBMhpMessageEvent *create(const CHBMhpMessageData &data) __asm__("FUN_08de4f44");

private:
    CHBMostOutMessage m_message;
};

class CHBDeviceAddressEvent : public CHBNetServiceEvent {
public:
    static CHBDeviceAddressEvent *create() __asm__("FUN_08de51e8");
    void setDeviceId(const unsigned short &deviceId) { m_deviceId = deviceId; }

private:
    unsigned short m_deviceId;
};

CHBString &toString(const CHBMessageStream &stream, CHBString &text) __asm__("FUN_0807d6fc");

extern const CHBTraceInfo traceMostChip __asm__("d_09d0ff8c");
extern const CHBTraceInfo traceMhpTransmitted __asm__("d_09d0ffd4");
extern const CHBTraceInfo traceMhpReceived __asm__("d_09d0ffe0");
extern const char s_communication[] __asm__("s_09858670");
extern const char s_transmitted[] __asm__("s_09858690");
extern const char s_received[] __asm__("s_098586b0");

void traceMostChipCommunication(int size, const unsigned char *data) __asm__("FUN_08de4bec");
void onMhpMessageTransmitted(CHBMostOutMessage *message) __asm__("FUN_08de4f7c");
void onMhpMessageReceived(CHBMostOutMessage *message) __asm__("FUN_08de500c");
void onDeviceAddressChanged(unsigned short deviceId) __asm__("FUN_08de5218");

void traceMostChipCommunication(int size, const unsigned char *data)
{
    CHBTrace trace(&traceMostChip);
    CHBMessageStream stream;
    stream.write(data, size);
    CHBString text;
    toString(stream, text);
    trace.info(s_communication, text.c_str());
}

void onMhpMessageTransmitted(CHBMostOutMessage *message)
{
    CHBTrace trace(&traceMhpTransmitted);
    trace.info(s_transmitted);
    CHBMhpMessageEvent *event = CHBMhpMessageEvent::create(CHBMhpMessageData(*message));
    event->send();
    delete message;
}

void onMhpMessageReceived(CHBMostOutMessage *message)
{
    CHBTrace trace(&traceMhpReceived);
    trace.info(s_received);
    CHBMhpMessageEvent *event = CHBMhpMessageEvent::create(CHBMhpMessageData(*message));
    event->send();
    delete message;
}

void onDeviceAddressChanged(unsigned short deviceId)
{
    CHBDeviceAddressEvent *event = CHBDeviceAddressEvent::create();
    event->setDeviceId(deviceId);
    event->send();
}
