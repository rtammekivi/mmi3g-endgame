/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiht=0x0808d130 _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK13CHBByteStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c */

#include "CDABTunerPresCtrl.h"

class MOSTHeader {
public:
    MOSTHeader(int fblock, int instance, int functionId, unsigned char opType, unsigned short length);
    ~MOSTHeader();

private:
    int m_0[3];
};

class MOSTMessage {
public:
    MOSTMessage(const MOSTHeader &header, const CHBByteStream &data, int retries, int priority);
    ~MOSTMessage();

private:
    int m_0[11];
};

class CHBThreadAddress {
public:
    CHBThreadAddress(int threadId, int flags);
    ~CHBThreadAddress() {}

private:
    int m_0[2];
};

class CHBQueueAddress {
public:
    CHBQueueAddress(unsigned short queueId, int flags);
    ~CHBQueueAddress() {}

private:
    int m_0[2];
};

class CHBMessageEvent {
public:
    static CHBMessageEvent *create(const MOSTMessage &message) __asm__("FUN_08065548");
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");
};

int hbThreadId() __asm__("FUN_08083014");

enum {
    OPTYPE_ABORT = 1,
    OPTYPE_ABORT_ACK = 7
};

void CDABTunerPresCtrl::sendAbort(unsigned short functionId, unsigned short handle, int acknowledged)
{
    unsigned char bytes[2];
    bytes[0] = handle >> 8;
    bytes[1] = handle;
    CHBByteStream data(2);
    data.writeData(bytes, 2);
    MOSTHeader header(0, m_device->getInstance(), functionId, !acknowledged ? OPTYPE_ABORT : OPTYPE_ABORT_ACK, data.size());
    MOSTMessage message(header, data, 0, 255);
    CHBMessageEvent *event = CHBMessageEvent::create(message);
    event->post(CHBThreadAddress(hbThreadId(), 0), CHBQueueAddress(m_device->getQueueId(), 0));
}
