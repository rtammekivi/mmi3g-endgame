#ifndef CGTMCSHMDEVCTRL_H
#define CGTMCSHMDEVCTRL_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

CHBString tmcCountryName(const unsigned short &country) __asm__("FUN_080d2ecc");

class CTmcAllocated {
public:
    void *operator new(unsigned size) throw();
};

class CTmcIdArray {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080d3950");

private:
    int m_count;
    int m_data[3];
};

class CTmcSourceSetting {
public:
    CHBString toString() const __asm__("FUN_080f64fc");

private:
    int m_data[6];
};

class CTmcSourceTable {
public:
    int count() const { return m_count; }
    const CTmcSourceSetting &operator[](int index) const __asm__("FUN_080d3790");

private:
    int m_count;
    int m_data[8];
};

class CTmcLocationTable {
public:
    CHBString toString() const __asm__("FUN_080f6690");

private:
    int m_data[2];
};

class CTmcLocationTables {
public:
    int count() const { return m_count; }
    const CTmcLocationTable &operator[](int index) const __asm__("FUN_080d3b18");

private:
    int m_count;
    int m_data[4];
};

class CTmcEventMessage {
public:
    CHBString toString() const __asm__("FUN_080f50a0");

private:
    int m_data[46];
};

class CTmcEventMessages {
public:
    int count() const { return m_count; }
    const CTmcEventMessage &operator[](int index) const __asm__("FUN_080d39a4");

private:
    int m_count;
    int m_data[48];
};

class CTmcWindowConfiguration {
public:
    void toString(CHBString &text) const __asm__("FUN_080f4014");

private:
    int m_bitmask;
    int m_halfSideLength;
    int m_interval;
    int m_enableDistanceFilter;
};

class CTmcMessageRequest {
public:
    CTmcMessageRequest(int messageId, int storageId, int details);

private:
    int m_data[5];
};

class CTmcMessageRequests {
public:
    CTmcMessageRequests();
    ~CTmcMessageRequests();
    void append(const CTmcMessageRequest &request) __asm__("FUN_080d3dd0");

private:
    int m_count;
    int m_capacity;
    CTmcMessageRequest *m_data;
    int m_default[5];
};

class CTmcDataListener {
public:
    CTmcDataListener() {}
    virtual ~CTmcDataListener();
    virtual void onMessages(int id);
    virtual void onFilterChanged(int id);
    virtual void onUpdate(int id);
};

class CGTmcDataHandler {
public:
    void requestMessages(const CTmcMessageRequests &requests, CTmcDataListener *listener, int context, int mode) __asm__("FUN_080de9d0");
};

struct CTmcCmdCtrlAttributes {
    const int &state() const { return m_state; }
    int m_0[36];
    int m_state;
    int m_148[8];
    int m_stateStatus;
};

class CTmcCmdCtrlClient {
public:
    int requestSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080d2fc0");
    const CTmcCmdCtrlAttributes *attributes() const { return m_attributes; }

private:
    int m_0[5];
    CTmcCmdCtrlAttributes *m_attributes;
};

class CSGTmcWndCmdStub;

class CGTmcWindowHandler : public CTmcAllocated {
public:
    CGTmcWindowHandler(CTmcDataListener *listener, CSGTmcWndCmdStub *stub, void *context);
    virtual ~CGTmcWindowHandler();
    virtual void registerWindowClient(const CHBString &name, int id, int size);
    virtual void unregisterWindowClient(int id);
    virtual void setState(int state);
    virtual void setCountry(int country);
    virtual void update();
    virtual CTmcCmdCtrlClient *client();
    virtual void setConfiguration(const CTmcWindowConfiguration &configuration);

private:
    int m_4[24];
};

class CSGTmcWndCmdStub {
public:
    CSGTmcWndCmdStub();
    virtual ~CSGTmcWndCmdStub();
    virtual void dispatch();
    virtual void getInterfaceVersion();
    virtual void setState(int state);
    virtual void setCurrentCountry(unsigned short country) __asm__("FUN_080edee4");
    virtual void setMessageDirectory();
    virtual void setChangeCount(int count);
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080edf60");
    virtual void setSourceState();
    virtual void setReception();
    virtual void setActive(char active);
    virtual void requestUnregisterWindowClient();
    virtual void requestRegisterWindowClient(const CHBString &name, const int &id, const int &size);
    virtual void requestSetTmcSourceTable(const CTmcSourceTable &table);
    virtual void requestGetTmcMessages(const CTmcIdArray &ids);
    virtual void requestGetTmcMessagesDetails(const CTmcIdArray &ids, const unsigned &details);
    virtual void requestSetConfiguration(const CTmcWindowConfiguration &configuration);
    virtual void responseSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080ed95c");
    virtual void responseTmcMessages(const CTmcEventMessages &messages) __asm__("FUN_080edfc0");
    virtual void onClientAttached();
    virtual void onClientDetached();

private:
    int m_4[46];
};

class CGTmcComponent {
public:
    CGTmcComponent();
    virtual ~CGTmcComponent();

private:
    int m_4[4];
};

class CGTmcShmDevCtrl : public CSGTmcWndCmdStub, public CGTmcComponent, public CTmcDataListener {
public:
    CGTmcShmDevCtrl(void *context);
    virtual ~CGTmcShmDevCtrl();
    virtual void setCurrentCountry(unsigned short country) __asm__("FUN_080d3454");
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080d3b50");
    virtual void requestRegisterWindowClient(const CHBString &name, const int &id, const int &size) __asm__("FUN_080d3204");
    virtual void requestSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080d388c");
    virtual void requestGetTmcMessages(const CTmcIdArray &ids) __asm__("FUN_080d3f9c");
    virtual void requestGetTmcMessagesDetails(const CTmcIdArray &ids, const unsigned &details) __asm__("FUN_080d3dec");
    virtual void requestSetConfiguration(const CTmcWindowConfiguration &configuration) __asm__("FUN_080d333c");
    virtual void responseSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080d37c8");
    virtual void responseTmcMessages(const CTmcEventMessages &messages) __asm__("FUN_080d39e0");
    virtual void onMessages(int id);
    virtual void onFilterChanged(int id);
    virtual void onUpdate(int id);

private:
    void registerInstance() __asm__("FUN_080d3000");

    CGTmcWindowHandler *m_windowHandler;
    CGTmcDataHandler *m_dataHandler;
};

#endif
