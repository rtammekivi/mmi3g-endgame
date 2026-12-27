/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c */
#include "CHBMOSTOverIPProxyDevice.h"

int hbThreadId() __asm__("FUN_08083014");
extern const unsigned short virtualDevice __asm__("d_0985a9a8");

extern const CHBTraceInfo traceProcess __asm__("d_09d10318");
extern const char s_process[] __asm__("s_0985a8bc");
extern const char s_file[] __asm__("s_0985a8ec");

void CHBMOSTOverIPProxyLogDev::processMOSTMessage(const CMoipMessageEvent &event)
{
    CHBTrace trace(&traceProcess);
    trace.info(s_process);
    if (!m_serializer)
        hbAssertFailed(84, s_file);
    else
        m_serializer->sendMostMessage(event.message);
}

inline int CHBMOSTOverIPProxyLogDev::isOpen() const
{
    return m_contextId != INVALID_CONTEXT_ID ? 1 : 0;
}

static inline unsigned short messageKey(const unsigned char &instanceId, const unsigned char &fblockId)
{
    return instanceId | fblockId << 8;
}

static inline unsigned short deviceKey(const unsigned char &instanceId, const unsigned char &fblockId)
{
    return fblockId << 8 | instanceId;
}

static inline int isSameDevice(const unsigned short &a, const unsigned short &b)
{
    return a == b;
}

int CHBMOSTOverIPProxyLogDev::sendMOSTMessageToClient(CMoipMessageHeader &message)
{
    if (message.m_instanceId == 0) {
        if (message.m_fblockId != m_fblockId)
            return 0;
    } else if (messageKey(message.m_instanceId, message.m_fblockId) != deviceKey(m_instanceId, m_fblockId)) {
        return 0;
    }
    if (isOpen()) {
        if (isSameDevice(virtualDevice, message.deviceId()))
            message.setDeviceId(0);
        CHBMostMessageEvent *event = createMessageEvent(message);
        CHBQueueAddress receiver(m_contextId, 0);
        CHBThreadAddress sender(hbThreadId(), 0);
        event->post(sender, receiver);
    }
    return 1;
}
