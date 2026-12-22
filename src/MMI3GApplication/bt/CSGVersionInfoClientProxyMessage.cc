/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBProxy.h"

class CVersionInfoData {
public:
    CVersionInfoData &operator=(const CVersionInfoData &other) __asm__("FUN_08fb9a14");

private:
    char m_0[4];
};

class CSGVersionInfoClientProxyData {
public:
    const CVersionInfoData &versionInfo() const { return m_versionInfo; }

private:
    CVersionInfoData m_versionInfo;
};

class CSGVersionInfoClientProxyMessage : public CHBProxyMessage {
public:
    const CSGVersionInfoClientProxyData &data() const { return m_data; }

private:
    CSGVersionInfoClientProxyData m_data;
};

class CSGVersionInfoClientProxy : public CHBProxy {
public:
    void handleMessage(const CSGVersionInfoClientProxyMessage &message) __asm__("FUN_08fba1a8");

private:
    char m_100[4];
    CVersionInfoData m_versionInfo;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09d782bc");

void CSGVersionInfoClientProxy::handleMessage(const CSGVersionInfoClientProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned response = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_versionInfo = message.data().versionInfo();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
