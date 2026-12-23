#ifndef CHDDMGRRESULT_H
#define CHDDMGRRESULT_H

#pragma interface

#include "CHddMgrJob.h"

class CHBByteStream {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int write(const void *data, int size);

private:
    int m_stream[4];
};

class CMostPayload {
public:
    CMostPayload();
    ~CMostPayload();
    CHBByteStream &stream() { return m_stream; }

private:
    int m_size;
    CHBByteStream m_stream;
};

class CHddMgrResult {
public:
    CHddMgrResult(const int &command, const CHddMgrRequester &requester);
    void send() __asm__("FUN_085348b4");

    int m_command;
    int m_error;
    int m_data;
    CMostPayload m_payload;
    CHddMgrRequester m_requester;
};

class CHddPartition {
public:
    CHddPartition();
    ~CHddPartition();

    CHBString m_name;
    CHBString m_device;
    long long m_blockSize;
    long long m_size;
    long long m_free;
    long long m_used;
};

class CHddPartitionSpace {
public:
    CHddPartitionSpace();
    ~CHddPartitionSpace();
    CHddPartitionSpace &operator=(const CHddPartitionSpace &space) __asm__("FUN_08539af8");

    int m_valid;
    CHBString m_name;
    int m_blockSize;
    long long m_size;
    long long m_free;
    long long m_used;
};

class CHddPartitionInfo {
public:
    CHddPartitionInfo();
    ~CHddPartitionInfo();
    CHddPartitionInfo &operator=(const CHddPartitionInfo &info) __asm__("FUN_08539b88");

    CHBString m_name;
    int m_mounted;
    int m_writable;
    int m_accessMode;
    int m_fileSystem;
    CHddPartitionSpace m_space;
};

class CHddPartitionList {
public:
    CHddPartitionList();
    CHddPartitionList(int capacity);
    ~CHddPartitionList();
    void append(const CHddPartition &partition) __asm__("FUN_08534264");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[12];
};

class CHddPartitionDetails {
public:
    CHddPartitionDetails();
    CHddPartitionDetails(int capacity);
    ~CHddPartitionDetails();
    void append(const CHddPartitionInfo &partition) __asm__("FUN_085343ec");

private:
    int m_data[17];
};

class CHddPartitionListResult {
public:
    CHddPartitionListResult(const CHddMgrRequester &requester);
    void send() __asm__("FUN_08535844");

    CHddPartitionList m_list;
    int m_error;
    CHddMgrRequester m_requester;
};

class CHddPartitionDetailsResult {
public:
    CHddPartitionDetailsResult(const CHddMgrRequester &requester);
    void send() __asm__("FUN_08535b2c");

    CHddPartitionDetails m_details;
    int m_error;
    CHddMgrRequester m_requester;
};

class CHddStrategyResult {
public:
    CHddStrategyResult(const int &strategy, const int &error, const CHddMgrRequester &requester);
    void send() __asm__("FUN_08534520");

private:
    const int m_strategy;
    int m_error;
    CHddMgrRequester m_requester;
};

enum EHddDeviceCommand {
    DCMD_HB_HDDMGR_GETSTATE_EXT = 0x40200551,
    DCMD_HB_HDDMGR_GETTEMP = 0x40300552,
    DCMD_HB_HDDMGR_GETHEIGHT = 0x40200553,
    DCMD_HB_HDDMGR_GETDRVSTATUS = 0x40200555,
    DCMD_HB_HDDMGR_GETDRVPARAMS = 0x40600556,
    DCMD_HB_HDDMGR_GETDRVSETTINGS = 0x40a00557,
    DCMD_HB_HDDMGR_GETDRIVEIDENTITY = 0x4090055c,
    DCMD_HB_HDDMGR_GETTIMINGSETTINGS = 0x4040055d,
    DCMD_HB_HDDMGR_SETHEIGHT = 0x80100558,
    DCMD_HB_HDDMGR_GETPATHSTRATEGY = 0xc1100559,
    DCMD_HB_HDDMGR_GETPATHINSCOPE = 0xc110055f,
    DCMD_HB_HDDMGR_GETDRIVESTATUS = 0x40100560,
    DCMD_HB_HDDMGR_EXECUTEDIAGNOSTICS = 0xc0100561,
    DCMD_HB_HDDMGR_GETSMARTTHRESHOLDS = 0x42000562,
    DCMD_HB_HDDMGR_GETSMARTDATA = 0x42000563,
    DCMD_HB_HDDMGR_GETSMARTLOG = 0xc2100564,
    DCMD_HB_HDDMGR_GETDRIVEREADY = 0x40100565,
    DCMD_HB_HDDMGR_GETPATHMOUNTINFO = 0xc1100567,
    DCMD_HB_HDDMGR_SETPATHMOUNTMODE = 0xc1100568,
    DCMD_HB_HDDMGR_TRIGGERDISKCHECK = 0x80200569,
    DCMD_HB_HDDMGR_SETPATHSTRATEGY = 0x8110055b,
    DCMD_HB_HDDMGR_SETSTATE = 0x8120055e,
    DCMD_HB_HDDMGR_GETPARTITIONINFO = 0xc134056a,
    DCMD_HB_HDDMGR_SETDEBUGMODE = 0x801005d0,
    DCMD_HB_HDDMGR_SETDEBUGSTATE = 0x801c05d1
};

struct CHddDeviceValue {
    unsigned m_value;
    int m_extra;
    int m_reserved;
    int m_status;
};

struct CHddDevicePath {
    CHddDeviceValue m_head;
    char m_path[256];
};

struct CHddDeviceSector {
    CHddDeviceValue m_head;
    char m_sector[512];
};

struct CHddDeviceState {
    int m_state;
    int m_next;
    unsigned m_flags;
    int m_reserved2[5];
};

struct CHddDeviceSetState {
    int m_state;
    int m_reserved[7];
    char m_path[256];
};

struct CHddDevicePartition {
    int m_index;
    char m_path[248];
    char m_252[8];
    char m_name[16];
    int m_blockSize;
    int m_sizeHigh;
    int m_sizeLow;
    int m_freeHigh;
    int m_freeLow;
    int m_usedHigh;
    int m_usedLow;
    unsigned m_flags;
};

bool readPartition(const CHddDevicePartition &device, CHddPartition &partition) __asm__("FUN_08533bdc");
void readPartitionInfo(const CHddDevicePartition &device, CHddPartitionInfo &info) __asm__("FUN_08533efc");
void hddMgrDeviceControl(CConnectionHandler *connection, unsigned command, void *data, int size, int *info,
                         int timeout, CTimeoutHandler &handler, int &error) __asm__("FUN_0853d7f8");
void hbAssert(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

#endif
