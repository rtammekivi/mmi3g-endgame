/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    char m_0[16];
};

class CSGBTTelephonyProxyData {
public:
    const int &value100() const { return m_value100; }
    const int &value104() const { return m_value104; }
    const int &value108() const { return m_value108; }
    const CHBPairList &pairs() const { return m_pairs; }

private:
    int m_value100;
    int m_value104;
    int m_value108;
    CHBPairList m_pairs;
};

class CSGBTTelephonyProxyMessage : public CHBProxyMessage {
public:
    const CSGBTTelephonyProxyData &data() const { return m_data; }

private:
    CSGBTTelephonyProxyData m_data;
};

class CSGBTTelephonyProxy : public CHBProxy {
public:
    void handleMessage(const CSGBTTelephonyProxyMessage &message) __asm__("FUN_08fb7998");

private:
    int m_value100;
    int m_value104;
    int m_value108;
    CHBPairList m_pairs;
};

void CSGBTTelephonyProxy::handleMessage(const CSGBTTelephonyProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_value100 = message.data().value100();
                break;
            case 0xc0000001:
                m_value104 = message.data().value104();
                break;
            case 0xc0000003:
                m_value108 = message.data().value108();
                break;
            case 0xc0000002:
                m_pairs = message.data().pairs();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
