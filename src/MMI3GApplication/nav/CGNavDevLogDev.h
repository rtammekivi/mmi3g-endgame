#ifndef CGNAVDEVLOGDEV_H
#define CGNAVDEVLOGDEV_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavLocation.h"

class CNavSelectionCriteria {
public:
    CNavSelectionCriteria();
    ~CNavSelectionCriteria();
    CNavSelectionCriteria &operator=(const CNavSelectionCriteria &other) __asm__("FUN_08e3abb0");

private:
    int m_data[14];
};

CNavSelectionCriteria &toSelectionCriteria(CNavSelectionCriteria &criteria, const CNavLocation &location) __asm__("FUN_08d89e58");
CNavLocation &toLocation(CNavLocation &location, const CNavSelectionCriteria &criteria) __asm__("FUN_08d8a1c8");
CHBString toString(const CNavSelectionCriteria &criteria) __asm__("FUN_08da0b38");

class CNavStringTable;
class CNavValueTable;
class CNavValueSpeakables;
class CLISelectionCriteria;

class CGNavDevLocationInputDevice {
public:
    explicit CGNavDevLocationInputDevice(unsigned char instance);
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual int startSelectionCriteria(const CNavSelectionCriteria &criteria);
    virtual int startTransform(const CNavSelectionCriteria &criteria);
    virtual int startValueCount(const CNavSelectionCriteria &criteria, const int &limit);
    virtual int startValueList(const CNavSelectionCriteria &criteria, const int &limit, const unsigned char &getOption,
                               const unsigned char &sortOption);
    virtual int startValueSpell(const CNavSelectionCriteria &criteria);
    virtual int startValueDetail(const CNavSelectionCriteria &criteria);
    virtual void unused9();
    virtual void unused10();
    virtual void prepareList(const CNavSelectionCriteria &criteria, const CHBString &parameters);
    virtual void getListInfo(const CNavSelectionCriteria &criteria, const CHBString &infoId, const CHBString &option);
    virtual void translateList(const CNavStringTable &list, const CHBString &from, const CHBString &to, const CHBString &option);
    virtual void unused14();
    virtual int getSelectionCriteria(int handle, CLISelectionCriteria &criteria, int remove);
    virtual int getTransform(int handle, CNavSelectionCriteria &criteria, int remove);
    virtual int getValueCount(int handle, int &count, int &hasMore, int remove);
    virtual int getValueList(int handle, unsigned char &resultOption, int &dataType, CNavValueTable &values,
                             CNavValueSpeakables &speakables, int remove);
    virtual int getValueSpell(int handle, CHBString &unique, CHBString &valid, int &isFullMatch, int remove);

private:
    int m_data[46];
};

class CGNavDevPositioningDevice {
public:
    explicit CGNavDevPositioningDevice(unsigned char instance);
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void getVicinityDescription(const CNavSelectionCriteria &criteria, int option);
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual int getVicinity(CNavSelectionCriteria &current, CNavSelectionCriteria &previous, CNavSelectionCriteria &next);

private:
    int m_data[46];
};

class CGNavDevStatusControlDevice {
public:
    explicit CGNavDevStatusControlDevice(unsigned char instance);
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual int requestACLine(int id, const CHBString &command);

private:
    int m_data[45];
};

class CGNavDevSystemDevice {
public:
    explicit CGNavDevSystemDevice(unsigned char instance);

private:
    int m_data[46];
};

class CGNavDevRouteGuidanceDevice {
public:
    explicit CGNavDevRouteGuidanceDevice(unsigned char instance);

private:
    int m_data[47];
};

class CGNavDevRouteMemoryDevice {
public:
    explicit CGNavDevRouteMemoryDevice(unsigned char instance);

private:
    int m_data[47];
};

class CGNavDevTrafficDevice {
public:
    explicit CGNavDevTrafficDevice(unsigned char instance);

private:
    int m_data[47];
};

class CGNavDevMapDevice {
public:
    explicit CGNavDevMapDevice(unsigned char instance);

private:
    int m_data[46];
};

class CGNavDevProxyClient;

class CGNavMostMetricSystem {
public:
    int set(int value) __asm__("FUN_08da0540");
    int send() __asm__("FUN_08188508");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
};

class CGNavMostStateOfOperation {
public:
    int set(int value) __asm__("FUN_08da058c");
    int send() __asm__("FUN_0818921c");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
};

class CGNavMostListFile {
public:
    int set(const CHBString &name) __asm__("FUN_08da06a4");
    int send() __asm__("FUN_081a25f8");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
};

class CGNavMostLocationInput {
public:
    void abort(unsigned short handle) __asm__("FUN_08c68c40");
};

class CGNavDevLogDevListener;

class CGNavMostDevice {
public:
    static CGNavMostDevice *create(unsigned char instance, CGNavDevProxyClient *client, int failed) __asm__("FUN_080b45e8");
    void connect() __asm__("FUN_08c6e434");
    void attach(CGNavDevLogDevListener *listener) __asm__("FUN_08c6f1bc");
    CGNavMostMetricSystem *metricSystem() __asm__("FUN_081a8aec");
    CGNavMostStateOfOperation *stateOfOperation() __asm__("FUN_081a8b64");
    CGNavMostListFile *listFile() __asm__("FUN_081a9474");
    CGNavMostLocationInput *selectionCriteria() __asm__("FUN_081a8c68");
};

class CGNavDevConfiguration {
public:
    static CGNavDevConfiguration *instance() __asm__("FUN_0818228c");
    virtual void unused0();
    virtual void unused1();
    virtual int internalInstance();
    virtual int externalInstance();
    CHBString name() __asm__("FUN_08182320");
};

inline int navInstanceId(int isExternal)
{
    CGNavDevConfiguration *configuration;
    if (isExternal) {
        configuration = CGNavDevConfiguration::instance();
        return configuration->externalInstance();
    }
    configuration = CGNavDevConfiguration::instance();
    return configuration->internalInstance();
}

template <class Device> class CGNavDevSelected {
public:
    explicit CGNavDevSelected(int isExternal) : m_device((int)navInstanceId(isExternal)) {}
    Device &device() { return m_device; }

private:
    Device m_device;
};

class CGNavDevSelectedMost {
public:
    CGNavDevSelectedMost(CGNavDevProxyClient *client, int isExternal)
        : m_device(CGNavMostDevice::create(navInstanceId(isExternal), client, 0))
    {
    }
    CGNavMostDevice *device() { return m_device; }

private:
    CGNavMostDevice *m_device;
};

class CGNavDevExternalDevices {
public:
    CGNavDevExternalDevices(CGNavDevProxyClient *client, int isExternal);
    CGNavMostDevice *most() { return m_most.device(); }
    CGNavDevLocationInputDevice &locationInput() { return m_locationInput.device(); }
    CGNavDevPositioningDevice &positioning() { return m_positioning.device(); }
    CGNavDevStatusControlDevice &statusControl() { return m_statusControl.device(); }

private:
    CGNavDevSelectedMost m_most;
    CGNavDevSystemDevice m_system;
    CGNavDevSelected<CGNavDevLocationInputDevice> m_locationInput;
    CGNavDevSelected<CGNavDevPositioningDevice> m_positioning;
    CGNavDevSelected<CGNavDevRouteGuidanceDevice> m_routeGuidance;
    CGNavDevSelected<CGNavDevRouteMemoryDevice> m_routeMemory;
    CGNavDevSelected<CGNavDevStatusControlDevice> m_statusControl;
    CGNavDevSelected<CGNavDevTrafficDevice> m_traffic;
    CGNavDevSelected<CGNavDevMapDevice> m_map;
};

class CGNavDevLogDev;

class CGNavDevLogDevOut {
public:
    void setMetricSystem(int metricSystem) __asm__("FUN_08da0824");
    void setStateOfOperation(int state) __asm__("FUN_08da08d8");
    void releaseListFile(const CHBString &name) __asm__("FUN_08da098c");
    int requestACLine(int id, const CHBString &command) __asm__("FUN_08da0a1c");
    void requestSDS_TranslateList(const CNavStringTable &list, const CHBString &from, const CHBString &to, const CHBString &option)
        __asm__("FUN_08da0a9c");
    void requestPos_VicinityDescription(const CNavSelectionCriteria &criteria, int option) __asm__("FUN_08da0b90");
    void requestSDS_GetListInfo(const CNavSelectionCriteria &criteria, const CHBString &infoId, const CHBString &option)
        __asm__("FUN_08da0c2c");
    void requestSDS_PrepareList(const CNavSelectionCriteria &criteria, const CHBString &parameters) __asm__("FUN_08da0cdc");
    int requestLI_ValueDetailGetStart(const CNavSelectionCriteria &criteria) __asm__("FUN_08da0d78");
    int requestLI_ValueSpellGetStart(const CNavSelectionCriteria &criteria) __asm__("FUN_08da0e0c");
    int requestLI_ValueListGetStart(const CNavSelectionCriteria &criteria, const int &limit, const unsigned char &getOption,
                                    const unsigned char &sortOption) __asm__("FUN_08da0ea0");
    int requestLI_ValueCountGetStart(const CNavSelectionCriteria &criteria, const int &limit) __asm__("FUN_08da0f60");
    int requestLI_LocationDescriptionTransformStart(const CNavSelectionCriteria &criteria) __asm__("FUN_08da1000");
    int requestLI_SelectionCriteriaStart(const CNavSelectionCriteria &criteria) __asm__("FUN_08da1094");

private:
    CGNavDevLogDev *m_logDev;
};

class CGNavDevConnection {
public:
    void setKind(int kind) __asm__("FUN_08d7b97c");
    void setConnected(int isConnected) __asm__("FUN_08d7b9a2");

private:
    int m_kind;
    int m_isConnected;
    int m_8;
};

class CGNavDevMostEvent;

class CGNavDevEventRouter {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void processEvent(const CGNavDevMostEvent &event);
    virtual void unused3();
    virtual void processConnection(const CGNavDevConnection &connection);
    void restart() __asm__("FUN_08d7ae78");
};

class CGNavDevLogDev {
public:
    CGNavDevExternalDevices &devices() { return m_devices; }
    CGNavDevLogDevOut &out() { return m_out; }
    CGNavDevEventRouter &router() { return m_router; }

private:
    char m_pad0[5196];
    CGNavDevExternalDevices m_devices;
    CGNavDevLogDevOut m_out;
    CGNavDevEventRouter m_router;
};

#endif
