/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGHydraMessageC1ERKiij=0x08c8a780 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI11CGLayerInfoEC1Ev=0x08c87b04 _ZN7CHBListI11CGLayerInfoEaSERKS1_=0x08c88e6c _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementEaSERKS1_=0x08c8800c _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListI17SGSingleContainerEaSERKS1_=0x08c8810c _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiEaSERKS0_=0x080d6bd4 _ZN7CHBListI15SGElementHandleEC1Ev=0x080af630 _ZN7CHBListI15SGElementHandleEaSERKS1_=0x08c87ef0 _ZN7CHBListI13SGElementTextEC1Ev=0x08c89ae4 _ZN7CHBListI13SGElementTextEaSERKS1_=0x08c88bb0 _Z10hbListCopyI18SGContainerElementEvPT_PKS1_i=0x08c87f28 _ZN7CHBListI18SGContainerElementEC1ERKS1_=0x08c87f98 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _Z10hbListCopyI17SGSingleContainerEvPT_PKS1_i=0x08c88044 _ZN7CHBListI17SGSingleContainerEC1ERKS1_=0x08c880b4 _ZN7CHBListI17SGSingleContainerED1Ev=0x08c87cec _Z10hbListCopyI15SGElementHandleEvPT_PKS1_i=0x08c87e2c _ZN7CHBListI15SGElementHandleEC1ERKS1_=0x08c87e9c _ZN7CHBListI15SGElementHandleED1Ev=0x080af978 _Z10hbListCopyI13SGElementTextEvPT_PKS1_i=0x08c88a70 _ZN7CHBListI13SGElementTextEC1ERKS1_=0x08c88b20 _ZN7CHBListI13SGElementTextED1Ev=0x08c88144 */
#define CHBLIST_CTOR_OUT_OF_LINE
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGHydraInterfaceStub.h"

extern const char sourceFileHydraStub[] __asm__("s_0980aa84");

template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHydraStub);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

template void hbListCopy(SGContainerElement *to, const SGContainerElement *from, int n);
template CHBList<SGContainerElement>::CHBList(const CHBList<SGContainerElement> &other);
template void hbListCopy(SGSingleContainer *to, const SGSingleContainer *from, int n);
template CHBList<SGSingleContainer>::CHBList(const CHBList<SGSingleContainer> &other);
template void hbListCopy(SGElementHandle *to, const SGElementHandle *from, int n);
template CHBList<SGElementHandle>::CHBList(const CHBList<SGElementHandle> &other);
template void hbListCopy(SGElementText *to, const SGElementText *from, int n);
template CHBList<SGElementText>::CHBList(const CHBList<SGElementText> &other);

void CGHydraInterfaceStub::responseSetPreferredScale(const int &requestId, const int &value)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000009);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_748 = value;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetPosition(const int &requestId, const SGMatchedPosition &position)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000008);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_positionAtHandle = position;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetElementHandles(const int &requestId, const CHBList<SGElementHandle> &handles)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000006);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_handles = handles;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetElementIds(const int &requestId, const CHBList<int> &ids)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000005);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_ids = ids;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseSetPositionUpdateFrequency(const int &requestId, const int &value)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000004);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_596 = value;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseFreeContainer(const int &requestId, const CHBList<SGSingleContainer> &containers)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000002);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_containersFreed = containers;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetSingleContainer(const int &requestId, const SGSingleContainer &container)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000001);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_container = container;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetContainersInArea(const int &requestId, const CHBList<SGContainerElement> &containers)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000003);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_containers = containers;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseGetExtendedElementInformation(const int &requestId, const CHBList<SGElementText> &texts)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000007);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = requestId;
        data.m_texts = texts;
        respond(client, message);
    }
}

void CGHydraInterfaceStub::responseText(const int &a, const CHBString &text, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        CGHydraMessage *message = new CGHydraMessage(m_clients[client].m_address, 512, 0x80000000);
        CGHydraMessageData &data = message->m_data;
        data.m_requestId = a;
        data.m_text = text;
        data.m_492 = b;
        respond(client, message);
    }
}
