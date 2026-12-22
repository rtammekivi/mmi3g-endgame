#ifndef CGSYNCSRCSRM_H
#define CGSYNCSRCSRM_H

#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo syncSourceInfo __asm__("d_09d7d8c0");
extern const char syncSourceFile[] __asm__("d_0997d82c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CChannelList;
class CSyncJob;
class CSyncJobTable;
class CSyncAllocatorClient;
class CMostPayload;

void queueJob(CSyncJobTable *jobs, CSyncJob *job) __asm__("FUN_09043c28");

class CSyncAllocator;
class CSyncMostAllocator;

class CSyncDevice {
public:
    virtual ~CSyncDevice();
    virtual void v2();
    virtual void v3();
    virtual int isInternal();
    virtual unsigned device();
    int isVerified(int source) __asm__("FUN_0903d2e4");
    unsigned quantity(int source) __asm__("FUN_0903d29c");
    int isVerifiedSink(int sink) __asm__("FUN_0903d30c");
    int isPending() const __asm__("FUN_0903bf04");
    int connect(CSyncAllocatorClient *client, int sink, int delay, unsigned char *channels, int count) __asm__("FUN_0903c150");
    int disconnect(CSyncAllocatorClient *client, int sink) __asm__("FUN_0903c26c");
    int isReady() const __asm__("FUN_0903bef0");
    int isLocked() const __asm__("FUN_0903bf1c");
    int isConnected() const __asm__("FUN_0903bf34");
    CSyncAllocator *allocator() __asm__("FUN_0874b3d8");
    CSyncMostAllocator *mostAllocator() __asm__("FUN_09033d70");
};

class CSyncDeviceTable {
public:
    CSyncDevice *find(unsigned address) __asm__("FUN_09038f2c");
};

class CSyncSourceResourceDescriptor {
public:
    virtual ~CSyncSourceResourceDescriptor();
    virtual int state();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int matches(CSyncSourceResourceDescriptor *other);
    unsigned short address() const __asm__("FUN_090339b8");
    unsigned long long key() const __asm__("FUN_090339e4");
    unsigned source() const __asm__("FUN_090339d0");
    unsigned instance() const __asm__("FUN_09033a08");
    unsigned block() const __asm__("FUN_09033a1c");
    int invalid() const __asm__("FUN_09033a40");
};

struct CSyncRoutingEvent {
    int m_0[6];
    int m_24;
    unsigned m_28;
};

class CSyncSink {
public:
    virtual ~CSyncSink();
    virtual int state();
    void setChannels(const CChannelList &channels) __asm__("FUN_0904a3e4");
    void setDelay(unsigned char delay) __asm__("FUN_09033bac");
    const CChannelList &channels() const __asm__("FUN_090370f8");
    int delay() const __asm__("FUN_0903710a");
};

class CChannelList {
public:
    CChannelList();
    CChannelList(int count);
    CChannelList(const CChannelList &other);
    ~CChannelList();
    CChannelList &operator=(const CChannelList &other) __asm__("FUN_08086194");
    int count() const { return m_count; }
    unsigned char &at(int index) __asm__("FUN_08085ef4");
    const unsigned char &operator[](int index) const __asm__("FUN_08085ec0");
    void append(const unsigned char &channel) __asm__("FUN_08066ae0");
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");
    void remove(int first, int last) __asm__("FUN_08412a04");

private:
    int m_count;
    int m_4[3];
};

CChannelList allocatedChannels(CSyncSink *sink) __asm__("FUN_0874af58");

class CSyncJobList {
public:
    CSyncJobList();
    CSyncJobList(const CSyncJobList &other);
    ~CSyncJobList();
    int count() const { return m_count; }
    bool isEmpty() const { return m_count == 0; }
    CSyncJob *&at(int index) __asm__("FUN_0805f3e4");
    CSyncJob *&operator[](int index) __asm__("FUN_0807193c");
    void append(CSyncJob *const &job) __asm__("FUN_0807bf28");
    void push(CSyncJob *const &job) __asm__("FUN_0805f580");
    void resize(int count, CSyncJob *const &job) __asm__("FUN_080774b0");
    void insert(int index, int count, CSyncJob *const &job) __asm__("FUN_0805f480");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_4[3];
};

class CSyncJob {
public:
    int id() const __asm__("FUN_090455c0");
    int state() const __asm__("FUN_090455e0");
    CSyncSink *sink() __asm__("FUN_090455d0");
    CSyncSourceResourceDescriptor *source() __asm__("FUN_0904572c");
    CSyncJobList &jobs() __asm__("FUN_0904580c");
    CSyncJob *principal() const __asm__("FUN_09033b9c");
    int isSubJob() const __asm__("FUN_09042710");
};

class CSyncJobTable {
public:
    CSyncJobTable(int mode, int source, int sink, int width);
    void reset() __asm__("FUN_090452b4");
    CSyncJobList deallocations(int count) __asm__("FUN_09044058");
    CSyncJobList allocations(int count) __asm__("FUN_0904412c");

private:
    int m_0[12];
};

struct CSyncSource {
    CSyncSource();
    ~CSyncSource();

    unsigned short m_0;
    unsigned char m_2;
    CSyncJobList m_4;
    CSyncJobTable *m_20;
    unsigned char m_24;
    unsigned short m_26;
    CSyncJob *m_28;
    CSyncJob *m_32;
    CSyncDevice *m_36;
    CChannelList m_40;
    int m_56;
};

class CSyncSubRequest {
public:
    CSyncSubRequest(int type);
    virtual ~CSyncSubRequest();
    virtual int type();
    void setWidth(unsigned char width) __asm__("FUN_09036cbc");

private:
    int m_4[2];
};

class CSyncSubRequestList {
public:
    void push(CSyncSubRequest *const &request) __asm__("FUN_0805f580");
};

struct CSyncSourceEntry {
    unsigned long long m_key;
    CSyncSource *m_source;
};

class CSyncSourceMap {
public:
    CSyncSourceMap();
    ~CSyncSourceMap();
    int count() const { return m_count; }
    const CSyncSourceEntry &operator[](int index) const __asm__("FUN_0874b424");
    int indexOf(const unsigned long long &key) const __asm__("FUN_0874b5bc");
    CSyncSourceEntry &at(int index) __asm__("FUN_09034054");
    int insert(const unsigned long long &key, CSyncSource *const &source) __asm__("FUN_090366b0");
    void remove(int index) __asm__("FUN_09034a30");

private:
    int m_count;
    int m_4[7];
};

class CSyncJobStateClient {
public:
    virtual void v1();
    virtual void deallocationFailed(CSyncJob *job);
    virtual void allocationFailed(CSyncJob *job);
    virtual void allocated(CSyncJob *job);
    virtual void allocationFaulty(CSyncJob *job);
    virtual void deallocated(CSyncJob *job);
    virtual void v7();
    virtual void failed(CSyncJob *job);
};

class CSyncJobQueue {
public:
    ~CSyncJobQueue();
    int count() const { return m_count; }
    CSyncJobTable *&at(int index) __asm__("FUN_0805f3e4");
    void push(CSyncJobTable *const &table) __asm__("FUN_0805f580");

private:
    int m_count;
    int m_4[3];
};

class CSyncChannelRoot {
public:
    virtual ~CSyncChannelRoot();

protected:
    int m_4[3];
    CSyncJobStateClient *m_16;
};

class CSyncChannelBase : public CSyncChannelRoot {
public:
    CSyncChannelBase(int device, int kind, int source, int sink, int width);
    virtual ~CSyncChannelBase();
    virtual void v2();
    virtual void v3();
    virtual void setState(int state) __asm__("FUN_09042744");
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual CSyncJobTable *pendingJobs(CSyncSourceResourceDescriptor *source);
    virtual void startAllocation(CSyncJob *job);
    virtual void startDeallocation(CSyncJob *job);
    virtual void v12();
    virtual void resetJobs(CSyncJobTable *jobs, int error);
    virtual void allocated(CSyncJob *job, int error);
    virtual void deallocated(CSyncJob *job, int error);
    virtual void failJob(CSyncJob *job, int error);
    void removeJobs(CSyncJobTable *jobs) __asm__("FUN_09042c44");
    void notifyJobState(CSyncJob *job, unsigned result) __asm__("FUN_09042774");
    void reset() __asm__("FUN_09042934");
    void processJobs() __asm__("FUN_090429b0");
    void notifyDeAllocRes(CSyncJob *job, unsigned result) __asm__("FUN_09042ecc");
    void notifyAllocRes(CSyncJob *job, unsigned result) __asm__("FUN_09042fd4");
    void unlock() __asm__("FUN_09042e88");

protected:
    CSyncJobTable *allocateJobs(int mode, int source, int sink, int width) __asm__("FUN_09043178");

    CSyncJobQueue m_20;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_state;
    int m_56;
};

class CSyncAllocatorClient {
public:
    CSyncAllocatorClient();
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
};

class CHBSyncClient;

class CMostPayload {
public:
    CMostPayload();
    CMostPayload(const CMostPayload &other);
    ~CMostPayload();
    CMostPayload &operator=(const CMostPayload &other) __asm__("FUN_0807d6b4");
    const unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_4.m_size; }
    void add(const unsigned char &value) { m_4.add(value); }

private:
    class CStream {
    public:
        int add(const unsigned char &value) __asm__("FUN_0805e97e");

        int m_0[3];
        unsigned m_size;
        int m_16;
    };

    int m_0;
    CStream m_4;
};

class CSyncLabel {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
};

class CHBSyncRouting {
public:
    int connect(CHBSyncClient *client, const CHBString &name, const CMostPayload &label, const CMostPayload &data) __asm__("FUN_08de7cac");
    void getStatus(int &status) const { status = m_status; }

    int m_0[28];
    int m_nameState;
    int m_statusState;
    int m_labelState;
    int m_124[5];
    CHBString m_name;
    int m_148;
    int m_status;
    CSyncLabel m_label;
};

class CDiagnosticsSlave {
public:
    virtual ~CDiagnosticsSlave();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void allocationFailed(unsigned device, unsigned block, unsigned char instance, unsigned char source);
    virtual void allocationDone(unsigned device, unsigned block, unsigned char instance, unsigned char source, const CChannelList &channels);
};

class CHBSyncClient {
public:
    CHBSyncClient();
    virtual ~CHBSyncClient();
    virtual void onSyncEvent();

private:
    char m_4[12];
};

class CGSyncSrcSRM : public CSyncChannelBase, public CSyncAllocatorClient, public CHBSyncClient {
public:
    CGSyncSrcSRM(int device, CSyncDeviceTable *devices, int source, int sink, int width, CHBSyncRouting *routing, CDiagnosticsSlave *diagnostics, unsigned internalChannels, unsigned short address, void *context);
    virtual ~CGSyncSrcSRM();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void handleExtAllocRes(int address, unsigned char block, int instance, unsigned char source, const CChannelList &channels, unsigned char delay, int success);
    virtual void v21();
    virtual void handleExtDeAllocRes(int address, unsigned char block, int instance, unsigned char source, int success);
    virtual void processEv(const CSyncRoutingEvent &event) __asm__("FUN_09034d1c");
    void allocateResult(int address, unsigned block, int instance, unsigned char source, const CChannelList &channels, unsigned char delay, int success) __asm__("FUN_09035310");
    CSyncJob *getPrincipalForSubJob(CSyncJob *job, CSyncSourceResourceDescriptor *resource) __asm__("FUN_09036100");
    int determineSubRequests(CSyncJob *job, CSyncSubRequestList &requests) __asm__("FUN_090362b4");
    CSyncJobTable *jobTable(CSyncSourceResourceDescriptor *source) __asm__("FUN_090366ec");
    void allocate(CSyncJob *job) __asm__("FUN_09035cf8");
    void deallocate(CSyncJob *job) __asm__("FUN_0903572c");
    int descriptorState(CSyncSourceResourceDescriptor *descriptor) __asm__("FUN_09033be8");
    int isAllocValid(const CChannelList &channels) __asm__("FUN_09033e70");
    int areChannelsUnique(const CChannelList &channels) __asm__("FUN_09033f34");
    int areChannelsFree(unsigned device, const CChannelList &channels) __asm__("FUN_0903411c");
    void handleReset(unsigned address) __asm__("FUN_09034320");
    void handleQD(unsigned address) __asm__("FUN_090343e4");
    void setNrExtChannels(int count) __asm__("FUN_09034590");
    void channelOwner(unsigned channel, char &block, char &instance, unsigned char &source) __asm__("FUN_09034068");
    CChannelList allocatedChannels(unsigned first) __asm__("FUN_0903469c");
    void handleAllocRes(int address, unsigned char source, const CChannelList &channels, unsigned char delay, int success) __asm__("FUN_09033da0");
    void deallocateResult(int address, unsigned block, int instance, unsigned char source, int success) __asm__("FUN_09035154");

private:
    CSyncSourceMap m_80;
    CSyncDeviceTable *m_112;
    CHBSyncRouting *m_116;
    unsigned short m_120;
    CDiagnosticsSlave *m_124;
    unsigned m_128;
    unsigned m_132;
    CSyncJobList m_136;
    void *m_152;
};

#endif
