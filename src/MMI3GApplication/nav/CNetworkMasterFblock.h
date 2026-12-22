#ifndef CNETWORKMASTERFBLOCK_H
#define CNETWORKMASTERFBLOCK_H

#pragma interface

#include "CInfotainmentRecorderFblock.h"

extern const CMostRange configurationControlRange __asm__("d_09d10020");

class CMostStartMethod : public CMostPropertyBase, public CMostPropertyClient {
public:
    CMostStartMethod();
    virtual void p0();
    virtual void c0();

protected:
    CMostItemList m_set;
    CMostItemList m_get;
    CMostItemList m_status;
    CMostItemList m_d8;
    CMostItemList m_result;
    int m_100[3];
    CMostErrorData m_error;
    int m_118[3];
    int m_124;
    int m_128[4];
    int m_138;
    int m_13c;
    int m_140[9];
};

class CNetworkMasterConfiguration : public CMostNotification {
public:
    CNetworkMasterConfiguration();
    virtual void p0();

private:
    CMostStringItem m_deltaFblockList;
    CMostSource m_configurationControl;
};

class CNetworkMasterCentralRegistry : public CMostNotification {
public:
    CNetworkMasterCentralRegistry();
    virtual void p0();

private:
    CMostStringItem m_address;
    CMostStringItem m_registry;
};

class CNetworkMasterStartMethod : public CMostStartMethod {
public:
    CNetworkMasterStartMethod();
    virtual void p0();
    virtual void c0();
};

class CNetworkMasterProperty {
public:
    CNetworkMasterProperty();

private:
    int m_0[69];
};

class CNetworkMasterFblock : public CMostControlFblock {
public:
    CNetworkMasterFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    virtual ~CNetworkMasterFblock();

private:
    void setNotificationMode(int mode) __asm__("FUN_0808e90a");
    void registerFunctions(unsigned char id, void *reserved) __asm__("FUN_08de6810");
    void registerFunction(void *function) __asm__("FUN_08091478");

    CNetworkMasterConfiguration m_configuration;
    CNetworkMasterCentralRegistry m_centralRegistry;
    CNetworkMasterStartMethod m_start;
    CNetworkMasterProperty m_property;
};

#endif
