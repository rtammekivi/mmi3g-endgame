#ifndef CGHYDRAINTERFACEPROXY_H
#define CGHYDRAINTERFACEPROXY_H

#pragma interface

#include "CGHydraInterface.h"

class CHBProxyListener;

struct CHBAddress {
    int m_0[4];
};

struct SGContainerHandle {
    SGContainerHandle() {}

    int m_high;
    int m_low;
};

struct SGLayerSelection {
    int m_0[5];
};

template <> CHBList<SGContainerHandle>::CHBList();
template <> CHBList<SGContainerHandle> &CHBList<SGContainerHandle>::operator=(const CHBList<SGContainerHandle> &other);
template <> CHBList<long long>::CHBList();
template <> CHBList<unsigned short>::CHBList();
template <> CHBList<unsigned short> &CHBList<unsigned short>::operator=(const CHBList<unsigned short> &other);

struct CGHydraRequestData {
    CGHydraRequestData();
    CGHydraRequestData(CHBMessageStream &stream);

    int m_0;
    int m_4;
    CHBList<SGContainerHandle> m_area;
    SGContainerHandle m_handle;
    CHBList<long long> m_36;
    SGLayerSelection m_selection;
    CHBString m_text;
    int m_updateFrequency;
    int m_preferredScale;
    unsigned short m_88;
    CHBList<SGElementHandle> m_elements;
    int m_112;
    int m_116;
    CHBList<unsigned short> m_attributes;
    int m_136;
    SGContainerHandle m_140;
};

class CGHydraRequestMessage {
public:
    CGHydraRequestMessage(const CHBAddress &address, unsigned id);
    CGHydraRequestMessage(CHBMessageStream &stream);
    virtual ~CGHydraRequestMessage();
    static CGHydraRequestMessage *create(CHBMessageStream &stream) __asm__("FUN_08c8bac0");
    void *operator new(size_t size) throw() __asm__("FUN_0807e738");

    char m_4[48];
    int m_sequence;
    CGHydraRequestData m_data;
};

class CHBProxyEndpoint {
public:
    virtual ~CHBProxyEndpoint();
    CHBAddress address() const __asm__("FUN_0809313c");
    void requestAttribute(CHBProxyListener *listener, unsigned id, int mode) __asm__("FUN_08094208");

protected:
    void send(CGHydraRequestMessage *message) __asm__("FUN_08093164");
    void track(unsigned responseId, int sequence, CHBProxyListener *listener) __asm__("FUN_08094130");

    char m_4[12];
    int m_sequence;
};

class CGHydraInterfaceProxy : public CHBProxyEndpoint {
public:
    void requestAttribute(CHBProxyListener *listener, unsigned id, int mode) __asm__("FUN_08c89700");
    int requestGetSingleContainer(CHBProxyListener *listener, const int &consumer, const int &scale,
                                  const SGContainerHandle &handle) __asm__("FUN_08c8979c");
    void requestSetPositionUpdateFrequency(int frequency) __asm__("FUN_08c8983c");
    void requestSetPreferredScale(int scale) __asm__("FUN_08c8986c");
    int requestGetExtendedElementInformation(CHBProxyListener *listener, const int &consumer, const int &type,
                                             const SGContainerHandle &handle, int element,
                                             const CHBList<unsigned short> &attributes) __asm__("FUN_08c89ce0");
    int requestGetContainersInArea(CHBProxyListener *listener, const int &consumer, const int &scale,
                                   const CHBList<SGContainerHandle> &area) __asm__("FUN_08c89dbc");

private:
    CGHydraRequestMessage *createRequest(unsigned id) const __asm__("FUN_08c8970c");
};

#endif
