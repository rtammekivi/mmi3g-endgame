#ifndef CHBLOGFUNCMOTHERDATACHANNEL_H
#define CHBLOGFUNCMOTHERDATACHANNEL_H

#pragma interface
#include "CHBLogFuncBase.h"

void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");

class CHBLogFuncDataChannel : public CHBLogFuncProperty {
public:
    CHBLogFuncDataChannel(unsigned short functionId);

    int m_channelData[17];
};

struct CHBDataChannel {
    static CHBDataChannel *create()
    {
        CHBDataChannel *channel = new CHBDataChannel;
        if (channel)
            hbMemset(channel, 0, sizeof(CHBDataChannel));
        return channel;
    }

    unsigned short m_id;
    CHBLogFuncBase *m_function;
    unsigned short m_functionId;
};

struct CHBDataChannelEntry {
    unsigned short m_id;
    CHBDataChannel *m_channel;
};

class CHBDataChannels {
public:
    CHBDataChannels();
    ~CHBDataChannels();
    int count() const { return m_count; }
    int find(const unsigned short &id) __asm__("FUN_08c6438c");
    CHBDataChannelEntry &at(int index) __asm__("FUN_08c63f5c");
    int insert(const unsigned short &id, CHBDataChannel *const &channel) __asm__("FUN_08c64acc");
    int remove(CHBDataChannel *channel) __asm__("FUN_08c64548");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncRemoveDataChannel {
public:
    int start(CHBLogFuncBase *mother, unsigned short functionId) __asm__("FUN_08c5a94c");
};

class CHBLogFuncConfigManager {
public:
    static CHBLogFuncConfigManager *instance() __asm__("FUN_08c59114");
    void release(CHBLogFuncConfig *config) __asm__("FUN_08c59a58");
};

class CHBLogFuncMotherDataChannel : public CHBLogFuncProperty {
public:
    virtual ~CHBLogFuncMotherDataChannel();
    virtual void reset();
    virtual void sendError(int opType, unsigned char code, CHBMessageStream info);

    void sendChannelErrorByte(int opType, unsigned short functionId, unsigned char code, unsigned char info)
        __asm__("FUN_08c63cb0");
    void sendChannelError(int opType, unsigned short functionId, unsigned char code, CHBMessageStream info)
        __asm__("FUN_08c63d74");
    CHBDataChannel *channel(unsigned short functionId) __asm__("FUN_08c63f70");
    int closeChannel(unsigned short id) __asm__("FUN_08c6441c");
    void removeChannel(unsigned short functionId) __asm__("FUN_08c64610");
    void addChannel(unsigned short id, unsigned short functionId) __asm__("FUN_08c64b08");

    void deleteChannel(CHBDataChannel *channel)
    {
        m_channels.remove(channel);
        if (m_device)
            m_device->m_functions.remove(channel->m_functionId);
        delete channel->m_function;
        delete channel;
    }
    void deleteChannels()
    {
        for (int i = m_channels.count() - 1; i >= 0; i--) {
            CHBDataChannel *channel = m_channels.at(i).m_channel;
            if (channel && channel->m_function)
                deleteChannel(channel);
        }
    }

    CHBDataChannels m_channels;
};

#endif
