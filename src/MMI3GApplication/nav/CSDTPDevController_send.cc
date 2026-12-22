/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDTPDevController.h"

class CACQueue;

CACQueue *sdtpQueue() __asm__("FUN_081fc134");
void *allocateMessage(CACQueue *queue, int size) __asm__("FUN_081fb790");
int sendMessage(CACQueue *queue, int size) __asm__("FUN_081fbdb8");
void copyMemory(void *destination, const void *source, int size) __asm__("FUN_08defb3c");

extern const char ringNotInit[] __asm__("s_09409d24");
extern const char ringStoreNotOk[] __asm__("s_09409d44");
extern const char ringStoreFailed[] __asm__("s_09409d70");
extern const char ringStored[] __asm__("s_09409d98");
extern const char setFilterRateName[] __asm__("s_09409db0");
extern const char setFilterPSIName[] __asm__("s_09409dc4");
extern const char setFilterGenericName[] __asm__("s_09409dd8");
extern const char getDataChannelName[] __asm__("s_09409df0");
extern const char configStateName[] __asm__("s_09409e08");
extern const char rxStateName[] __asm__("s_09409e18");
extern const char ringWritten[] __asm__("s_09409e24");
extern const char ringAllocationFailed[] __asm__("s_09409e48");
extern const char serviceMappingName[] __asm__("s_09409eb8");
extern const CHBTraceInfo writeRingTrace __asm__("d_09a75e1c");

struct CSDTPSendMessage {
    CSDTPSendMessage(int id)
    {
        m_header.m_sequence = sdtpRing.nextSequence();
        m_header.m_id = id;
    }
    int size(const void *end) const { return (const char *)end - (const char *)this; }

    CSDTPHeader m_header;
    union {
        int m_value;
        unsigned short m_channel;
        struct {
            int m_configured;
            int m_value;
        } m_configuration;
        struct {
            unsigned short m_channel;
            int m_bits;
            unsigned char m_services[32];
        } m_mapping;
    } m_data;
};

void CSDTPDevController::storeData(const void *data, int size, const CHBString &name)
{
    if (!sdtpRing.isInit())
        m_logger.warning(2, ringNotInit, name.c_str());
    else if (!sdtpRing.isInitAndStoreIsOk(0))
        m_logger.warning(2, ringStoreNotOk, name.c_str());
    else if (sdtpRing.storeData(data, size))
        m_logger.error(2, ringStoreFailed, name.c_str());
    else
        m_logger.info(2, ringStored, name.c_str());
}

void CSDTPDevController::sendSetFilterRate()
{
    int state = m_proxy->m_filterState;
    int result = m_proxy->m_filterResult;
    if (state == 2) {
        CSDTPSendMessage message(5060);
        message.m_data.m_value = result;
        storeData(&message, 12, CHBString(setFilterRateName));
    }
}

void CSDTPDevController::sendSetFilterPSI()
{
    int state = m_proxy->m_filterState;
    int result = m_proxy->m_filterResult;
    if (state == 2) {
        CSDTPSendMessage message(5056);
        message.m_data.m_value = result;
        storeData(&message, 12, CHBString(setFilterPSIName));
    }
}

void CSDTPDevController::sendSetFilterGeneric()
{
    int state = m_proxy->m_filterState;
    int result = m_proxy->m_filterResult;
    if (state == 2) {
        CSDTPSendMessage message(5058);
        message.m_data.m_value = result;
        storeData(&message, 12, CHBString(setFilterGenericName));
    }
}

void CSDTPDevController::sendSDTPGetDataChannel()
{
    CSDTPSendMessage message(5050);
    unsigned short *channel = &message.m_data.m_channel;
    *channel = m_proxy->m_dataChannel;
    CHBString name(getDataChannelName);
    storeData(&message, message.size(channel) + sizeof(*channel), name);
}

void CSDTPDevController::sendConfigState()
{
    int state = m_proxy->m_configurationState;
    const int *configuration = &m_proxy->m_configured;
    if (state == 2) {
        CSDTPSendMessage message(5052);
        int configured;
        if (configuration[0])
            configured = 1;
        else
            configured = 0;
        message.m_data.m_configuration.m_configured = configured;
        message.m_data.m_configuration.m_value = configuration[1];
        storeData(&message, 16, CHBString(configStateName));
    }
}

void CSDTPDevController::sendRxState()
{
    int state = m_proxy->m_receiveState;
    const int &value = m_proxy->m_receiving;
    int receiving = value;
    if (state == 2) {
        CSDTPSendMessage message(5051);
        message.m_data.m_value = receiving;
        storeData(&message, 12, CHBString(rxStateName));
    }
}

void CSDTPDevController::writeRing(const void *header, int headerSize, const CHBLogdevStream &data, const CHBString &name)
{
    CHBTrace trace(&writeRingTrace);
    int size = data.size() + headerSize;
    char *message = (char *)allocateMessage(sdtpQueue(), size);
    if (message) {
        copyMemory(message, header, headerSize);
        char *body = message + headerSize;
        copyMemory(body, data.data(), data.size());
        sendMessage(sdtpQueue(), size);
        m_logger.info(2, ringWritten, name.c_str(), data.size());
        trace.info(ringWritten, name.c_str(), data.size());
    } else {
        m_logger.warning(2, ringAllocationFailed, name.c_str(), size);
        trace.info(ringAllocationFailed, name.c_str(), size);
    }
}

void CSDTPDevController::sendServiceMapping()
{
    int state = m_proxy->m_serviceState;
    const CChannelList &services = m_proxy->m_services;
    if (state == 2) {
        CSDTPSendMessage message(5054);
        message.m_data.m_mapping.m_channel = m_proxy->m_serviceChannel;
        int count = services.size();
        if (count > 32)
            count = 32;
        message.m_data.m_mapping.m_bits = count * 8;
        for (int i = 0; i < count; i++)
            message.m_data.m_mapping.m_services[i] = services.at(i);
        int offset = message.size(&message.m_data);
        CHBString name(serviceMappingName);
        storeData(&message, offset + sizeof(message.m_data), name);
    }
}
