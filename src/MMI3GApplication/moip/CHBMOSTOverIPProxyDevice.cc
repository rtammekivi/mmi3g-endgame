/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMostOutMessageC1Ev=0x0808cd14 _ZN17CHBMostOutMessageD1Ev=0x0808cdc0 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN18CMoipFunctionBlockC2EiiPvS0_S0_=0x0808fc4c _ZN24CHBMOSTOverIPProxyDeviceC1EiiPvS0_=0x08df305c _ZTV24CHBMOSTOverIPProxyDevice=0x0985a95c _ZN16CHBContextIdListC1Eii=0x08df3034 */
#include "CHBMOSTOverIPProxyDevice.h"

extern const CHBTraceInfo traceProcess __asm__("d_09d10330");
extern const CHBTraceInfo traceClients __asm__("d_09d10324");
extern const char s_process[] __asm__("s_0985a9cc");
extern const char s_toClients[] __asm__("s_0985a9fc");
extern const char s_toClient[] __asm__("s_0985aa34");
extern const char s_file[] __asm__("s_0985a9ac");
int hbThreadId() __asm__("FUN_08083014");
CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");

enum { FUNCTION_NOTIFICATION = 1, FUNCTION_NOTIFICATION_CHECK };

CHBMOSTOverIPProxyDevice::CHBMOSTOverIPProxyDevice(int fblockId, int instanceId, void *client, void *control)
    : CMoipFunctionBlock(fblockId, instanceId, client, control, 0), m_serializer(0), m_clients(0, 3)
{
}

static inline void setDeviceId(CHBMostOutMessage &message, const unsigned char &high, const unsigned char &low)
{
    message.address[0] = high;
    message.address[1] = low;
}

static inline void setTarget(CHBMostOutMessage &message, const unsigned char &fblockId, const unsigned char &instanceId)
{
    message.fblockId = fblockId;
    message.instanceId = instanceId;
}

void CHBMOSTOverIPProxyDevice::changeInstanceId(unsigned char instanceId)
{
    CMoipFunctionBlock::changeInstanceId(instanceId);
    CHBMostOutMessage message;
    setDeviceId(message, 1, 0);
    setTarget(message, 1, 0);
    message.setFunctionId(0);
    message.setOperation(0);
    CHBOutputStream &output = *reinterpret_cast<CHBOutputStream *>(reinterpret_cast<char *>(&message.data) + 4);
    output << fblockId() << this->instanceId() << instanceId;
    message.setDataLength(message.data.m_size);
    if (!m_serializer)
        hbAssertFailed(186, s_file);
    else
        m_serializer->sendMostMessage(message);
}

static inline int functionIdOf(const CHBMostOutMessage &message)
{
    signed char low = message.function[1];
    signed char high = message.function[0];
    return static_cast<unsigned char>(low) | static_cast<unsigned char>(high) << 8;
}

static inline unsigned char *dataBytes(const CHBMostOutMessage &message)
{
    return const_cast<unsigned char *>(streamBytes(&message.data));
}

void CHBMOSTOverIPProxyDevice::processMOSTMessage(const CMoipMessageEvent &event)
{
    CHBTrace trace(&traceProcess);
    trace.info(s_process);
    unsigned short contextId = event.contextId;
    m_clients.insert(contextId);
    if (!m_serializer)
        hbAssertFailed(98, s_file);
    else {
        int functionId = functionIdOf(event.message);
        if (functionId == FUNCTION_NOTIFICATION) {
            if ((unsigned)event.message.data.m_size > 2 && (dataBytes(event.message)[2] | dataBytes(event.message)[1] << 8) == 0) {
                unsigned short deviceId = INTERNAL_DEVICE_ID;
                dataBytes(event.message)[1] = deviceId >> 8;
                dataBytes(event.message)[2] = deviceId;
            }
        } else if (functionId == FUNCTION_NOTIFICATION_CHECK) {
            if ((unsigned)event.message.data.m_size > 1 && (dataBytes(event.message)[1] | dataBytes(event.message)[0] << 8) == 0) {
                unsigned short deviceId = INTERNAL_DEVICE_ID;
                dataBytes(event.message)[0] = deviceId >> 8;
                dataBytes(event.message)[1] = deviceId;
            }
        }
        m_serializer->sendMostMessage(event.message);
    }
}

static inline unsigned short messageKey(unsigned char instanceId, const unsigned char &fblockId)
{
    return instanceId | fblockId << 8;
}

static inline unsigned short deviceKey(const CMoipFunctionBlock *device)
{
    return device->fblockId() << 8 | device->instanceId();
}

int CHBMOSTOverIPProxyDevice::sendMOSTMessageToClients(CMoipMessageHeader &message)
{
    CHBTrace trace(&traceClients);
    trace.info(s_toClients);
    if (messageKey(message.instance(), message.fblock()) != deviceKey(this))
        return 0;
    if (message.deviceId() == INTERNAL_DEVICE_ID)
        message.setDeviceId(0);
    for (int i = 0; i < m_clients.count(); i++) {
        CHBMostMessageEvent *event = createMessageEvent(message);
        CHBThreadAddress sender(hbThreadId(), 0);
        unsigned short client = m_clients.at(i);
        CHBQueueAddress receiver(client, 0);
        event->post(sender, receiver);
        trace.info(s_toClient, messageKey(message.instance(), message.fblock()));
    }
    return 1;
}
