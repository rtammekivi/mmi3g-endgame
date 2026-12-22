#ifndef CHDDMGRINT_H
#define CHDDMGRINT_H

#pragma interface

#include "CHBTrace.h"
#include "CHddMgrDriveJob.h"
#include "CHddMgrStub.h"

enum EHddMgrResult { HDDMGR_OK = 512, HDDMGR_OK_SMART = 513, HDDMGR_FAILED = 516 };
extern "C" void *clearBytes(void *, int, unsigned) __asm__("FUN_0804b7cc");

class CHddSmartScales {
public:
    CHddSmartScales() { clearBytes(m_values, 0, sizeof(m_values)); }

    float m_values[14];
};

class CHddSmartLog {
public:
    CHddSmartLog();
    ~CHddSmartLog();
    CHddSmartLog &operator=(const CMostPayload &payload) __asm__("FUN_0807d6b4");

    int m_data[6];
    int m_result;
};

class CHddMgrIntBase {
public:
    CHddMgrIntBase();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setPowerState(const int &state);
    virtual void setDriveState(const int &state);
    virtual void setOperation(const CHddOperation &operation);
    virtual void setTemperature(const CHddTemperature &temperature);
    virtual void setSmartValues(const CHddSmartValues &values);
    virtual void setDriveStatus(int status);
    virtual void setHeight(int height);
    virtual void setModes(const CHddModes &modes);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void responseGetPartitions(const CHddPartitionList &partitions, const int &error);
    virtual void vf33();
    virtual void responseSetStrategy(const int &result, const int &error);
    virtual void vf35();
    virtual void responseSetState(const int &result, const int &error);
    virtual void responseGetPathInScope(const int &inScope, const int &error);
    virtual void responseGetPowerMode(const int &mode, const int &error);
    virtual void responseStartSelfTest(const int &result, const int &error);
    virtual void responseSmartThresholds(const CHddSmartLog &log, const int &error);
    virtual void responseSmartData(const CHddSmartLog &log, const int &error);
    virtual void responseSmartLog(const CHddSmartLog &log, const int &error);
    virtual void responseGetDriveReady(const int &status, const int &error);
    virtual void responseDebugMode(const int &error);
    virtual void vf45();
    virtual void updateSelfTest(const int &state, const int &error);
    virtual void responseRemountPartition(const int &mode, const int &request, const int &error);
    virtual void responseGetMountMode(const int &mode, const int &request, const int &error);
    virtual void responseGetPartitionDetails(const CHddPartitionDetails &info, const int &error);

protected:
    int getJob() __asm__("FUN_0806fb00");
    void setJob(int job) __asm__("FUN_0806f7f0");
    const int &driveState() const { return m_driveState; }

    char m_4[104];
    int m_powerState;
    int m_driveState;
    CHddOperation m_operation;
    CHddTemperature m_temperature;
    CHddSmartValues m_smartValues;
    int m_driveStatus;
    int m_height;
    CHddModes m_modes;
    int m_powerStateValid;
    int m_driveStateValid;
    int m_operationValid;
    int m_temperatureValid;
    int m_smartValuesValid;
    int m_driveStatusValid;
    int m_heightValid;
    int m_modesValid;
};

class CHddMgrInt : public CHddMgrIntBase {
public:
    CHddMgrInt();
    void handleResult(const CHddMgrResult &result) __asm__("FUN_08530ae4");
    void handleState(const CHddDriveState &state) __asm__("FUN_08531fe8");
    void handleSettings(const CHddDriveSettings &settings) __asm__("FUN_08530f78");
    void handleIdentity(const CHddDriveIdentity &identity) __asm__("FUN_08531290");
    void requestStartSelfTest(const int &type) __asm__("FUN_085317d0");
    void requestSmartThresholds() __asm__("FUN_08531890");
    void requestSmartData() __asm__("FUN_08531940");
    void requestSmartLog(const int &sector) __asm__("FUN_085319f0");
    void requestRemountPartition(const int &mode, const CHBString &path, const int &request) __asm__("FUN_08531cc8");
    void requestGetMountMode(const CHBString &path) __asm__("FUN_08531d70");
    void requestGetPartitions(const CHBString &path) __asm__("FUN_085328f8");
    void requestGetPartitionDetails(const CHBString &path) __asm__("FUN_08532a20");
    int isIdentityValid() const { return m_identityValid; }
    const CHddDriveIdentity &identity() const { return m_identity; }

private:
    void adjustError(int &error) __asm__("FUN_08530ab4");
    void updateDriveState(const CHddDriveState &state) __asm__("FUN_08530e98");
    void updateModes(const CHddDriveState &state) __asm__("FUN_08531efc");

    CHddSmartScales m_scales;
    int m_540;
    int m_544;
    int m_connected;
    int m_identityValid;
    CHddDriveIdentity m_identity;
    CHddTimingSettings m_timing;
    CHddMgrInt_Access *m_access;
    int m_settingsValid;
};

#endif
