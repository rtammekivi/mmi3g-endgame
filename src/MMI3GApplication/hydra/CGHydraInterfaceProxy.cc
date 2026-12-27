/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN21CGHydraRequestMessageC1ERK10CHBAddressj=0x08c8b680 _ZN21CGHydraRequestMessageC1ER16CHBMessageStream=0x08c8ba90 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI17SGContainerHandleEaSERKS1_=0x08c89d84 _ZN7CHBListI17SGContainerHandleEC1ERKS1_=0x08c89c74 _Z10hbListCopyI17SGContainerHandleEvPT_PKS1_i=0x08c89c24 _ZN7CHBListItEaSERKS0_=0x0808ab5c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGHydraInterfaceProxy.h"

extern const char sourceFileHydraProxy[] __asm__("s_0980aacc");

template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileHydraProxy);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

template void hbListCopy(SGContainerHandle *to, const SGContainerHandle *from, int n);
template CHBList<SGContainerHandle>::CHBList(const CHBList<SGContainerHandle> &other);

CGHydraRequestMessage *CGHydraInterfaceProxy::createRequest(unsigned id) const
{
    return new CGHydraRequestMessage(address(), id);
}

int CGHydraInterfaceProxy::requestGetSingleContainer(CGHydraInterfaceListener *listener, const int &consumer, const int &scale,
                                                     const SGContainerHandle &handle)
{
    track(0x80000001, ++m_sequence, listener);
    CGHydraRequestMessage *message = createRequest(1);
    CGHydraRequestData &data = message->m_data;
    data.m_0 = consumer;
    data.m_4 = scale;
    data.m_handle = handle;
    message->m_sequence = m_sequence;
    send(message);
    return m_sequence;
}

void CGHydraInterfaceProxy::requestAttribute(unsigned id, CGHydraInterfaceListener *listener)
{
    CHBProxyEndpoint::requestAttribute(id, listener);
}

int CGHydraInterfaceProxy::requestGetContainersInArea(CGHydraInterfaceListener *listener, const int &consumer, const int &scale,
                                                      const CHBList<SGContainerHandle> &area)
{
    track(0x80000003, ++m_sequence, listener);
    CGHydraRequestMessage *message = createRequest(3);
    CGHydraRequestData &data = message->m_data;
    data.m_0 = consumer;
    data.m_4 = scale;
    data.m_area = area;
    message->m_sequence = m_sequence;
    send(message);
    return m_sequence;
}

CGHydraRequestMessage *CGHydraRequestMessage::create(CHBMessageStream &stream)
{
    return new CGHydraRequestMessage(stream);
}

int CGHydraInterfaceProxy::requestGetExtendedElementInformation(CGHydraInterfaceListener *listener, const int &consumer,
                                                                const int &type, const SGContainerHandle &handle,
                                                                const int element,
                                                                const CHBList<unsigned short> &attributes)
{
    track(0x80000007, ++m_sequence, listener);
    CGHydraRequestMessage *message = createRequest(11);
    CGHydraRequestData *const data = &message->m_data;
    data->m_0 = consumer;
    data->m_112 = type;
    data->m_handle = handle;
    data->m_116 = element;
    data->m_attributes = attributes;
    message->m_sequence = m_sequence;
    send(message);
    return m_sequence;
}
