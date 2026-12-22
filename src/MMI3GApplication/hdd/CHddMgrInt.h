#ifndef CHDDMGRINT_H
#define CHDDMGRINT_H

#pragma interface

#include "CHBTrace.h"
#include "CHddMgrJob.h"

enum EHddMgrResult { HDDMGR_OK = 512, HDDMGR_OK_SMART = 513, HDDMGR_FAILED = 516 };
class CHddSmartLog {
public:
    CHddSmartLog();
    ~CHddSmartLog();

private:
    int m_data[7];
};

class CHddPartitionList {
public:
    CHddPartitionList(int);
    ~CHddPartitionList();

private:
    int m_data[13];
};

class CHddPartitionDetails {
public:
    CHddPartitionDetails(int);
    ~CHddPartitionDetails();

private:
    int m_data[17];
};

class CHddMgrInt {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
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
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void responseStartSelfTest(const int &result, const int &error);
    virtual void responseSmartThresholds(const CHddSmartLog &log, const int &error);
    virtual void responseSmartData(const CHddSmartLog &log, const int &error);
    virtual void responseSmartLog(const CHddSmartLog &log, const int &error);
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void updateSelfTest(const int &state, const int &error);
    virtual void responseRemountPartition(const int &mode, const CHBString &partition, const int &error);
    virtual void responseGetMountMode(const int &result, const int &mode, const int &error);
    virtual void responseGetPartitionDetails(const CHddPartitionDetails &info, const int &error);

    void requestStartSelfTest(const int &mode) __asm__("FUN_085317d0");
    void requestSmartThresholds() __asm__("FUN_08531890");
    void requestSmartData() __asm__("FUN_08531940");
    void requestSmartLog(const int &sector) __asm__("FUN_085319f0");
    void requestRemountPartition(const int &mode, const CHBString &path, const CHBString &partition) __asm__("FUN_08531cc8");
    void requestGetMountMode(const CHBString &path) __asm__("FUN_08531d70");
    void requestGetPartitions(const CHBString &path) __asm__("FUN_085328f8");
    void requestGetPartitionDetails(const CHBString &path) __asm__("FUN_08532a20");

private:
    int getJob() __asm__("FUN_0806fb00");

    char m_4[544];
    int m_connected;
    char m_228[40];
    CHddMgrInt_Access *m_access;
};

#endif
