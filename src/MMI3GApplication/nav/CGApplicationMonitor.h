#ifndef CGAPPLICATIONMONITOR_H
#define CGAPPLICATIONMONITOR_H

#pragma interface

#include "CGDeviceScanner.h"

class CGAppMonSlaveDiagnostics {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void storeError(unsigned char diagAddress);
};

class CGAppMonSlave : public CHBTimerListener {
public:
    enum ErrorState { ERROR_NONE, ERROR_PENDING, ERROR_STORED };

    CGAppMonSlave();
    CGAppMonSlave(unsigned short nodeAddress);
    virtual ~CGAppMonSlave();
    virtual void processEvent(CHBTimerEvent &event) __asm__("FUN_08de5dd4");

    void reset() __asm__("FUN_08de5d98");
    void startErrorStorage(unsigned char diagAddress) __asm__("FUN_08de5e60");
    void setAnswered() __asm__("FUN_08de5e88");
    const unsigned short &nodeAddress() const { return m_nodeAddress; }
    unsigned char requests() const { return m_requests; }
    void countRequest() { m_requests++; }
    int isAnswered() const { return m_isAnswered; }
    int errorState() const { return m_errorState; }

private:
    CHBTimer m_timer;
    CGAppMonSlaveDiagnostics *m_diagnostics;
    unsigned short m_nodeAddress;
    unsigned char m_requests;
    int m_isAnswered;
    int m_errorState;
    unsigned char m_diagAddress;
};

struct CGAppMonSlaveOrder {
    int compare(const CGAppMonSlave &a, const CGAppMonSlave &b) const __asm__("FUN_08de1ba0");
};

class CGAppMonSlaveList {
public:
    CGAppMonSlaveList(int allowDuplicates);
    ~CGAppMonSlaveList();

    int count() const { return m_count; }
    CGAppMonSlave &at(int index) __asm__("FUN_08de1d00");
    void reset() __asm__("FUN_08de27d8");

private:
    int m_count;
    int m_capacity;
    CGAppMonSlave *m_data;
    CGAppMonSlave m_default;
    int m_allowDuplicates;
    CGAppMonSlaveOrder m_order;
};

class CGApplicationMonitor : public CHBTimerListener {
public:
    CGApplicationMonitor(CGDeviceScanner *scanner, CHBNetworkMasterDiagStub *diagnostics,
                         CHBMOSTServiceAddressList *services, CHBNetServiceWrapper *netService);
    virtual ~CGApplicationMonitor();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual void processEvent(CHBTimerEvent &event) __asm__("FUN_08de22f4");
    void onInicMsg(const CHBMostChipMessage &message) __asm__("FUN_08de1d14");
    void stop() __asm__("FUN_08de1a44");
    void restart(const CHBContextIdList &devices) __asm__("FUN_08de281c");
    void update(const CHBContextIdList &devices) __asm__("FUN_08de2624");

private:
    enum State {
        STATE_OFF,
        STATE_START_DELAY,
        STATE_WAIT_FOR_PROPERTY,
        STATE_WAIT_FOR_MONITORING1,
        STATE_WAIT_FOR_MONITORING2,
        STATE_IDLE
    };

    int nextNode() __asm__("FUN_08de1e40");
    void sendApplicationMonitorRequest(int node) __asm__("FUN_08de1ed4");
    void resetAnsweredNodes() __asm__("FUN_08de1f58");
    unsigned char diagAddress(int position) __asm__("FUN_08de2064");
    void checkForErrorStorage() __asm__("FUN_08de20c8");
    void triggerMonitoring() __asm__("FUN_08de21b4");

    CHBNetworkMasterDiagStub *m_diagnostics;
    int m_state;
    unsigned char m_isEnabled;
    int m_node;
    CGDeviceScanner *m_scanner;
    CHBMOSTServiceAddressList *m_services;
    CHBNetServiceWrapper *m_netService;
    CHBTimer m_startDelay;
    CHBTimer m_wait;
    CHBTimer m_propertyTimeout;
    CHBTimer m_cycle;
    CGAppMonSlaveList m_slaves;
};

#endif
