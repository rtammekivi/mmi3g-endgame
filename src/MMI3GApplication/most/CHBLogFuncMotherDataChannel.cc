/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CHBLogFuncBase9sendErrorEih16CHBMessageStream=0x08c6df84 _ZN18CHBLogFuncPropertyD2Ev=0x08c5cd20 _ZN15CHBDataChannelsD1Ev=0x08c6405c _ZN21CHBLogFuncDataChannelC1Et=0x08c6bfec _ZTV27CHBLogFuncMotherDataChannel=0x09803668 _ZN27CHBLogFuncMotherDataChannelD1Ev=0x08c647ac _ZN27CHBLogFuncMotherDataChannelD0Ev=0x08c646e0 _ZN27CHBLogFuncMotherDataChannel5resetEv=0x08c64584 _ZN27CHBLogFuncMotherDataChannel9sendErrorEih16CHBMessageStream=0x08c63e4c */
#include "CHBLogFuncMotherDataChannel.h"
#include "CHBLogFuncDataChannel.h"
#include "CHBLogFuncRemoveDataChannel.h"

extern const char fileName[] __asm__("s_098036d8");

void CHBLogFuncMotherDataChannel::sendChannelErrorByte(int opType, unsigned short functionId, unsigned char code,
    unsigned char info)
{
    CHBMessageStream stream;
    unsigned char high = functionId >> 8;
    unsigned char low = functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    stream.writeByte(info);
    CHBLogFuncBase::sendError(opType, code, stream);
}

void CHBLogFuncMotherDataChannel::sendChannelError(int opType, unsigned short functionId, unsigned char code,
    CHBMessageStream info)
{
    CHBMessageStream stream;
    unsigned char high = functionId >> 8;
    unsigned char low = functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    int size = info.m_size;
    if (size > 0) {
        unsigned char *data = new unsigned char[size];
        if (data) {
            int count = info.read(data, size);
            if (count)
                stream.write(data, count);
            delete[] data;
        }
    }
    CHBLogFuncBase::sendError(opType, code, stream);
}

void CHBLogFuncMotherDataChannel::sendError(int opType, unsigned char code, CHBMessageStream info)
{
    sendChannelError(opType, m_functionId, code, info);
}

CHBDataChannel *CHBLogFuncMotherDataChannel::channel(unsigned short functionId)
{
    CHBDataChannel *result = 0;
    for (int i = 0; i < m_channels.count(); i++) {
        CHBDataChannel *channel = m_channels.at(i).m_channel;
        if (channel->m_functionId == functionId) {
            result = channel;
            break;
        }
    }
    return result;
}

int CHBLogFuncMotherDataChannel::closeChannel(unsigned short id)
{
    int result = 0;
    CHBDataChannel *channel = 0;
    int index = m_channels.find(id);
    if (index != -1)
        channel = m_channels.at(index).m_channel;
    if (!m_device) {
        hbAssertFailed(189, fileName);
    } else if (channel) {
        CHBLogFuncRemoveDataChannel *method = m_device->removeDataChannel();
        if (method)
            result = method->start(this, channel->m_functionId);
    }
    return result;
}

void CHBLogFuncMotherDataChannel::reset()
{
    deleteChannels();
}

void CHBLogFuncMotherDataChannel::removeChannel(unsigned short functionId)
{
    CHBDataChannel *channel = this->channel(functionId);
    if (!m_device)
        return;
    if (!channel)
        return;
    unsigned short id = channel->m_id;
    m_channels.remove(channel);
    m_device->m_functions.remove(channel->m_functionId);
    delete channel->m_function;
    delete channel;
    CHBLogFuncEvent event(23);
    unsigned short device = this->device()->address();
    event.m_device = device;
    event.m_functionId = m_functionId;
    event.m_8 = -1;
    event.m_12 = -1;
    event.m_16 = id;
    notify(&event);
}

CHBLogFuncMotherDataChannel::~CHBLogFuncMotherDataChannel()
{
    deleteChannels();
    CHBLogFuncConfigManager::instance()->release(m_config);
}

void CHBLogFuncMotherDataChannel::addChannel(unsigned short id, unsigned short functionId)
{
    CHBLogFuncDataChannel *function = new CHBLogFuncDataChannel(functionId);
    if (function && m_device) {
        function->setDevice(m_device);
        CHBDataChannel *channel = CHBDataChannel::create();
        channel->m_id = id;
        channel->m_function = function;
        channel->m_functionId = functionId;
        m_channels.insert(id, channel);
        m_device->m_functions.insert(functionId, function);
        CHBLogFuncEvent event(22);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = id;
        notify(&event);
    }
}
