/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZN7CHBListI11CGLayerInfoEaSERKS1_=0x08c88e6c _ZN7CHBListI17SGSingleContainerEaSERKS1_=0x08c8810c _ZN7CHBListI18SGContainerElementEaSERKS1_=0x08c8800c _ZN7CHBListIiEaSERKS0_=0x080d6bd4 _ZN7CHBListI15SGElementHandleEaSERKS1_=0x08c87ef0 _ZN7CHBListI13SGElementTextEaSERKS1_=0x08c88bb0 */
#pragma interface
#define CHBLIST_CTOR_OUT_OF_LINE
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGHydraInterface.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &other)
    {
        if (this != &other) {
            m_major = other.m_major;
            m_minor = other.m_minor;
            m_patch = other.m_patch;
        }
        return *this;
    }

private:
    short m_major;
    short m_minor;
    short m_patch;
};

struct CGHydraResponseData : CGHydraMessageData {
    const int &requestId() const { return m_requestId; }
    const CHBString &text() const { return m_text; }
    const int &size() const { return m_492; }
    const SGSingleContainer &container() const { return m_container; }
    const CHBList<SGSingleContainer> &multipleContainers() const { return m_containersFreed; }
    const CHBList<SGContainerElement> &containers() const { return m_containers; }
    const int &success() const { return m_596; }
    const CHBList<int> &ids() const { return m_ids; }
    const CHBList<SGElementHandle> &handles() const { return m_handles; }
    const CHBList<SGElementText> &texts() const { return m_texts; }
    const SGMatchedPosition &positionAtHandle() const { return m_positionAtHandle; }
    const int &value748() const { return m_748; }
};

class CGHydraInterfaceMessage {
public:
    enum Type { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };

    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CGHydraResponseData &data() const { return m_data; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_44[12];
    CGHydraResponseData m_data;
};

class CGHydraInterfaceProxyReceiver {
public:
    void onHydraMessage(const CGHydraInterfaceMessage &message) __asm__("FUN_08c89e28");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned responseId, unsigned id, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[58];
    CHBList<CGLayerInfo> m_layers;
    SGMatchedPosition m_position;
    SGNavigableRange m_range;
    SGErrorPending m_error;
    int m_scale;
    int m_584[17];
    int m_requestId;
    CHBString m_sharedMemoryName;
    int m_sharedMemorySize;
    CHBList<SGContainerElement> m_containers;
    SGSingleContainer m_container;
    CHBList<SGSingleContainer> m_multipleContainers;
    int m_success;
    CHBList<int> m_ids;
    CHBList<SGElementHandle> m_handles;
    CHBList<SGElementText> m_texts;
    SGMatchedPosition m_positionAtHandle;
    int m_916;
};

struct CGHydraRequestMap {
    char m_0[28];
    unsigned *m_responseIds;
};

extern const CGHydraRequestMap hydraRequestMap __asm__("d_09d0af28");

void CGHydraInterfaceProxyReceiver::onHydraMessage(const CGHydraInterfaceMessage &message)
{
    unsigned id = message.m_id;
    unsigned responseId = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case CGHydraInterfaceMessage::Attribute:
        isValid = 1;
    case CGHydraInterfaceMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_layers = message.data().m_layers;
                break;
            case 0xc0000001:
                m_position = message.data().m_position;
                break;
            case 0xc0000002:
                m_range = message.data().m_range;
                break;
            case 0xc0000003:
                m_error = message.data().m_error;
                break;
            case 0xc0000004:
                m_scale = message.data().m_scale;
                break;
            }
        }
        break;
    case CGHydraInterfaceMessage::Response:
        isValid = 1;
    case CGHydraInterfaceMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000000:
                m_requestId = message.data().requestId();
                m_sharedMemoryName = message.data().text();
                m_sharedMemorySize = message.data().size();
                break;
            case 0x80000003:
                m_requestId = message.data().requestId();
                m_containers = message.data().containers();
                break;
            case 0x80000001:
                m_requestId = message.data().requestId();
                m_container = message.data().container();
                break;
            case 0x80000002:
                m_requestId = message.data().requestId();
                m_multipleContainers = message.data().multipleContainers();
                break;
            case 0x80000004:
                m_requestId = message.data().requestId();
                m_success = message.data().success();
                break;
            case 0x80000005:
                m_requestId = message.data().requestId();
                m_ids = message.data().ids();
                break;
            case 0x80000006:
                m_requestId = message.data().requestId();
                m_handles = message.data().handles();
                break;
            case 0x80000007:
                m_requestId = message.data().requestId();
                m_texts = message.data().texts();
                break;
            case 0x80000008:
                m_requestId = message.data().requestId();
                m_positionAtHandle = message.data().positionAtHandle();
                break;
            case 0x80000009:
                m_requestId = message.data().requestId();
                m_916 = message.data().value748();
                break;
            }
        }
        break;
    case CGHydraInterfaceMessage::RequestRejected:
    case CGHydraInterfaceMessage::RequestCancelled: {
        unsigned mapped = hydraRequestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            responseId = mapped;
        }
        break;
    }
    }
    dispatch(responseId, id, type, message.m_sequence);
}
