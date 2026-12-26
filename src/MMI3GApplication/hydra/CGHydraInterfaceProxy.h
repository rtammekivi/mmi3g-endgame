#ifndef CGHYDRAINTERFACEPROXY_H
#define CGHYDRAINTERFACEPROXY_H

#pragma interface

#include "CGHydraInterface.h"

class CGHydraInterfaceListener;
class CGClientConsumer;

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
    int m_preferredScale;
    int m_updateFrequency;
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
    CHBProxyEndpoint(const char *client, const char *server, int interface, const void *description, int *states,
                     int *requests);
    virtual ~CHBProxyEndpoint();
    CHBAddress address() const __asm__("FUN_0809313c");
    void requestAttribute(unsigned id, CGHydraInterfaceListener *listener) __asm__("FUN_08094208");

protected:
    void send(CGHydraRequestMessage *message) __asm__("FUN_08093164");
    void track(unsigned responseId, int sequence, CGHydraInterfaceListener *listener) __asm__("FUN_08094130");

    char m_4[12];
    int m_sequence;
};

struct SGContainerUpdate {
    int m_type;
    unsigned m_layer;
    unsigned long long m_old;
    unsigned long long m_new;
    SGArea m_area;
};

class CGHydraInterfaceProxy : public CHBProxyEndpoint {
public:
    enum { Valid = 2 };

    CGHydraInterfaceProxy(const char *client, const char *server);
    int requestCreate(CGHydraInterfaceListener *listener, const int &consumer) __asm__("FUN_08c89750");
    void requestFreeContainer(const SGSingleContainer &container) __asm__("FUN_08c89800");
    void requestAttribute(unsigned id, CGHydraInterfaceListener *listener) __asm__("FUN_08c89700");
    int requestGetSingleContainer(CGHydraInterfaceListener *listener, const int &consumer, const int &scale,
                                  const SGContainerHandle &handle) __asm__("FUN_08c8979c");
    void requestSetPreferredScale(int scale) __asm__("FUN_08c8983c");
    void requestSetPositionUpdateFrequency(int frequency) __asm__("FUN_08c8986c");
    int requestGetExtendedElementInformation(CGHydraInterfaceListener *listener, const int &consumer, const int &type,
                                             const SGContainerHandle &handle, int element,
                                             const CHBList<unsigned short> &attributes) __asm__("FUN_08c89ce0");
    int requestGetContainersInArea(CGHydraInterfaceListener *listener, const int &consumer, const int &scale,
                                   const CHBList<SGContainerHandle> &area) __asm__("FUN_08c89dbc");
    const CHBList<CGLayerInfo> &getLayers() const { return m_layers; }
    const SGContainerUpdate &getContainerUpdate() const { return m_containerUpdate; }
    const SGMatchedPosition &getPosition() const { return m_position; }
    const SGArea &getNavigableRange() const { return m_navigableRange; }
    const unsigned &getErrorPending() const { return m_errorPending; }
    int getPositionState() const { return m_positionState; }
    int getNavigableRangeState() const { return m_navigableRangeState; }
    int getErrorState() const { return m_errorState; }
    const int &getResponseElement() const { return m_responseElement; }
    CGClientConsumer *const &getResponseConsumer() const { return m_responseConsumer; }
    const CHBString &getSharedMemoryName() const { return m_sharedMemoryName; }
    const unsigned &getSharedMemorySize() const { return m_sharedMemorySize; }
    const SGSingleContainer &getResponseContainer() const { return m_responseContainer; }
    const int &getResponseSuccess(int &layer) const
    {
        layer = m_620[1];
        return m_success;
    }
    const CHBList<SGContainerElement> &getResponseContainers(int &layer) const
    {
        layer = m_responseLayer;
        return m_responseContainers;
    }

    int m_20[20];
    CHBList<CGLayerInfo> m_layers;
    SGMatchedPosition m_position;
    SGContainerUpdate m_containerUpdate;
    SGArea m_navigableRange;
    unsigned m_errorPending;
    int m_layersState;
    int m_positionState;
    int m_containerState;
    int m_navigableRangeState;
    int m_errorState;
    int m_604[3];
    int m_responseLayer;
    int m_620[7];
    int m_responseElement;
    CGClientConsumer *m_responseConsumer;
    CHBString m_sharedMemoryName;
    unsigned m_sharedMemorySize;
    CHBList<SGContainerElement> m_responseContainers;
    SGSingleContainer m_responseContainer;
    CHBList<SGSingleContainer> m_responseMultipleContainers;
    int m_success;
    CHBList<int> m_responseIds;
    CHBList<SGElementHandle> m_responseHandles;
    CHBList<SGElementText> m_responseTexts;
    SGMatchedPosition m_responsePosition;
    int m_916;

private:
    CGHydraRequestMessage *createRequest(unsigned id) const __asm__("FUN_08c8970c");
};

const void *getHydraInterfaceDescription() __asm__("FUN_08c8989c");
CGHydraInterfaceProxy *openHydraInterface(const char *name) __asm__("FUN_08c896cc");
void closeHydraInterface(CGHydraInterfaceProxy *proxy) __asm__("FUN_08c896f4");

#endif
