#ifndef CGTMCCMDCTRL_H
#define CGTMCCMDCTRL_H

#pragma interface

#include "tmcEvents.h"
#include "CGTmcData.h"
#include "CGTmcShmDevCtrlCmdCtrl.h"
#include "CTmcDataFSM.h"
#include "CTmcSharedMemoryReader.h"
#include "CTmcStorageIdUpdates.h"

class CTmcClients {
public:
    CTmcClients();
    ~CTmcClients();
    int count() const { return m_count; }
    CGTmcData *&operator[](int index) __asm__("FUN_0805f3e4");
    CGTmcData *&last() __asm__("FUN_0805f418");
    void append(CGTmcData *const &client) __asm__("FUN_0805f580");

private:
    int m_count;
    int m_data[3];
};

class CTmcNames : public CTmcStringList {
public:
    CTmcNames();
    ~CTmcNames();
    int find(const CHBString &name) const __asm__("FUN_080af8b8");
    CHBString &last() __asm__("FUN_080e4a84");
    void removeLast() __asm__("FUN_080e3b3c");
};

class CTmcMemoryInfo {
public:
    CTmcMemoryInfo();

    CHBString m_path;
    int m_pid;
    int m_length;
    int m_offset;
    int m_address;
};

class CTmcMessageAlarm : public CGTmcComponent {
public:
    CTmcMessageAlarm();
    ~CTmcMessageAlarm();
    int initialize(CTmcDataFSM *fsm) __asm__("FUN_080eaaac");
    void start() __asm__("FUN_080e9bb4");
    void stop() __asm__("FUN_080e9c1c");

private:
    int m_20[16];
};

class CTmcLocationTableEntry {
public:
    CTmcLocationTableEntry();

    signed char m_country;
    signed char m_table;
    short m_version;
    CHBString m_name;
};

class CTmcLocationTableList : public CTmcLocationTables {
public:
    CTmcLocationTableList();
    ~CTmcLocationTableList();
    void append(const CTmcLocationTableEntry &entry) __asm__("FUN_080e50b8");
    void clear() __asm__("FUN_080e5228");
};

class CTmcDetailsQueue {
public:
    CTmcDetailsQueue(CTmcMessageAlarm *alarm, CTmcDataFSM *fsm);
    ~CTmcDetailsQueue();
    void request(CGTmcData *client, int clientId, const CTmcMessageRequests &requests) __asm__("FUN_080e9844");

private:
    int m_0[88];
};

class CGTmcCmdCtrl : public CGTmcComponent, public CSGTmcCmdCtrlStub, public ITmcDataActionHandler {
public:
    CGTmcCmdCtrl();
    virtual ~CGTmcCmdCtrl();
    virtual void v56();
    virtual void requestRegisterClientListener(const CHBString &name, const int &hierarchy);
    virtual void v52();
    virtual void requestSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080e4d48");
    virtual void responseSetTmcSourceTable(const CTmcSourceTable &table) __asm__("FUN_080e4c84");
    virtual void setState(int state);
    virtual void setCurrentCountry(const CTmcCountry &country) __asm__("FUN_080e3694");
    virtual void setMessageDirectory(int directory);
    virtual void setAvailableLocationTables(const CTmcLocationTables &tables) __asm__("FUN_080e4bc0");
    virtual void v32();
    virtual void v36();
    virtual void v48();
    virtual void setReception(int reception);
    virtual void doUpdate(CTmcStorageIdUpdates &updates) __asm__("FUN_080e43a0");
    virtual void doRefreshAll() __asm__("FUN_080e49c0");
    virtual void doInit(const CHBString &path, const int &pid, const int &length, const int &offset, const int &address)
        __asm__("FUN_080e38d0");
    virtual void doAddClient(const CHBString &name) __asm__("FUN_080e4e60");
    virtual void doConnectClient() __asm__("FUN_080e5368");
    virtual void doContinue() __asm__("FUN_080e3b68");
    virtual void doStopAlarm() __asm__("FUN_080e3bd8");
    virtual void v88();
    virtual void v92();
    virtual void doAddLocationTable(const signed char &country, const signed char &table, const short &version,
                                    const CHBString &name, const int &isMoreFollowing) __asm__("FUN_080e5274");
    virtual void doRequestDetails(const CTmcMessageRequests &requests, const CHBString &name, const int &clientId)
        __asm__("FUN_080e42f4");
    virtual void v104();
    virtual void v108();
    virtual void v112();
    virtual void v116();
    virtual void v120();
    virtual void v124();
    virtual void doReportError(const int &event) __asm__("FUN_080e3de0");
    virtual void v132();
    virtual void v136();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void doSetAvailability(const signed char &availability) __asm__("FUN_080e3f68");
    virtual void v156();
    virtual void doRefreshClient() __asm__("FUN_080e4aac");
    virtual void v164();
    virtual void doUnregisterClients() __asm__("FUN_080e4294");
    virtual void doSetSubscription(const signed char &subscription) __asm__("FUN_080e4014");

private:
    void incrementUseCount(const int &storageId, int increment) __asm__("FUN_080e3ca0");

    CTmcClients m_clients;
    CTmcNames m_newClients;
    CTmcNames m_refreshClients;
    CTmcDataFSM *m_fsm;
    CTmcMemoryInfo m_memoryInfo;
    CTmcMessageMemory m_memory;
    CTmcMessageAlarm m_alarm;
    CTmcLocationTableList m_locationTables;
    CTmcDetailsQueue m_details;
};

#endif
