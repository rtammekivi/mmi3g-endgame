/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CHDBlendingAttribute {
public:
    CHDBlendingAttribute &operator=(const CHDBlendingAttribute &other) __asm__("FUN_08f6c77c");

private:
    char m_0[4];
};

class CSGHDTunerProxyData {
public:
    const int &status() const { return m_status; }
    const CHDBlendingAttribute &blending() const { return m_blending; }

private:
    int m_status;
    CHDBlendingAttribute m_blending;
};

class CSGHDTunerProxyMessage : public CHBProxyMessage {
public:
    const CSGHDTunerProxyData &data() const { return m_data; }

private:
    CSGHDTunerProxyData m_data;
};

class CSGHDTunerProxy : public CHBProxy {
public:
    void handleMessage(const CSGHDTunerProxyMessage &message) __asm__("FUN_08fadca0");

private:
    int m_status;
    CHDBlendingAttribute m_blending;
};

void CSGHDTunerProxy::handleMessage(const CSGHDTunerProxyMessage &message)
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
                m_status = message.data().status();
                break;
            case 0xc0000001:
                m_blending = message.data().blending();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
