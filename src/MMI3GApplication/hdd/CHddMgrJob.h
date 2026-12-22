#ifndef CHDDMGRJOB_H
#define CHDDMGRJOB_H

#pragma interface

#include "CHBString.h"

void *operator new(unsigned) throw() __asm__("FUN_0807e738");

enum EHddMgrError { HDDMGR_NO_ERROR = 0, HDDMGR_BAD_ARGUMENT = 4, HDDMGR_NOT_READY = 5 };
enum EHddMgrClient {
    HDDMGR_CLIENT_NONE = 0,
    HDDMGR_CLIENT_PROXY = 2,
    HDDMGR_CLIENT_DEBUG = 3,
    HDDMGR_CLIENT_INTERNAL = 4
};

enum EHddMgrCommand {
    HDDMGR_GET_PARTITIONS = 0,
    HDDMGR_GET_STRATEGY = 1,
    HDDMGR_SET_STRATEGY = 2,
    HDDMGR_SET_STATE = 3,
    HDDMGR_GET_PATH_IN_SCOPE = 4,
    HDDMGR_GET_DRIVE_STATUS = 5,
    HDDMGR_START_SELF_TEST = 6,
    HDDMGR_READ_SMART_THRESHOLDS = 7,
    HDDMGR_READ_SMART_DATA = 8,
    HDDMGR_READ_SMART_LOG = 9,
    HDDMGR_GET_DRIVE_READY = 10,
    HDDMGR_DEBUG_MODE = 11,
    HDDMGR_SWITCH_TO_STATE = 12,
    HDDMGR_ENTER_DEBUG_MODE = 13,
    HDDMGR_SET_HEIGHT = 14,
    HDDMGR_SET_FULLY_OPERABLE = 15,
    HDDMGR_SET_TEMPERATURE = 16,
    HDDMGR_REMOUNT_PARTITION = 17,
    HDDMGR_GET_MOUNT_MODE = 18,
    HDDMGR_TRIGGER_DISK_CHECK = 19,
    HDDMGR_GET_PARTITION_DETAILS = 20
};

class CHddMgrRequester {
public:
    CHddMgrRequester(const int &client, int job);

    int m_client;
    int m_job;
};

class CHBJob {
public:
    CHBJob();
    virtual ~CHBJob();

private:
    int m_job[8];
};

class CConnectionHandler;
CConnectionHandler *hddMgrConnection() __asm__("FUN_0853d284");

class CTimeoutHandler {
public:
    CTimeoutHandler();
    void setTimeout(int milliseconds) __asm__("FUN_0853cec4");
    int isTimeLeft() __asm__("FUN_0853cf00");
    int isTimeLeft(unsigned milliseconds) __asm__("FUN_0853cf80");

private:
    unsigned long long m_timeout;
    unsigned long long m_start;
    int m_active;
};

class CHddMgrJob : public CHBJob {
public:
    CHddMgrJob(const CHddMgrRequester &requester, int command, const CHBString *path, int option, int data);
    bool execute() __asm__("FUN_08535d2c");

private:
    void setHeight() __asm__("FUN_08533c8c");
    void triggerDiskCheck() __asm__("FUN_08533e38");
    void getStrategy() __asm__("FUN_08534540");
    void getMountMode() __asm__("FUN_085348d4");
    void remountPartition() __asm__("FUN_08534a40");
    void setDebugMode() __asm__("FUN_08534b90");
    void sendDebugCommand() __asm__("FUN_08534d74");
    void getDriveReady() __asm__("FUN_08534e9c");
    void readSmart() __asm__("FUN_08534f38");
    void startSelfTest() __asm__("FUN_085350c8");
    void getDriveStatus() __asm__("FUN_085351fc");
    void getPathInScope() __asm__("FUN_085352b0");
    void setState() __asm__("FUN_08535404");
    void setStrategy() __asm__("FUN_08535550");
    void getPartitions() __asm__("FUN_08535864");
    void getPartitionDetails() __asm__("FUN_08535b4c");
    void setFullyOperable() __asm__("FUN_08533d40");
    void setTemperature() __asm__("FUN_08533dbc");

    CHddMgrRequester m_requester;
    int m_command;
    CHBString m_path;
    int m_option;
    int m_data;
    CConnectionHandler *m_connection;
    CTimeoutHandler m_timeout;
};

class CHddMgrInt_Access {
public:
    CHddMgrInt_Access();
    void addJob(CHddMgrJob *job) __asm__("FUN_08533a14");
};

#endif
