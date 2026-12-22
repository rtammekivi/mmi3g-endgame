#ifndef CHBCENTRALRESOURCEMANAGER_H
#define CHBCENTRALRESOURCEMANAGER_H

#include "CJobTable.h"
#include "CRPMEvent.h"

#pragma interface

class CSyncSinkRequest;

class CSyncSinkRequestList {
public:
    void push(CSyncSinkRequest *const &request) __asm__("FUN_0805f580");
};

class CDescriptorList : public CPointerList {
public:
    CDescriptorList();
    CResourceDescriptorBase *&at(int index) __asm__("FUN_0805f3e4");
    void resize(int count, CResourceDescriptorBase *const &descriptor) __asm__("FUN_080774b0");
};

class CSyncResourceManager {
public:
    virtual void allocate(CGRPMJob *job);
    virtual void deallocate(CGRPMJob *job);
    virtual void v2();
    virtual void reset();
    virtual void v4();
    virtual int subRequests(CGRPMJob *job, CDescriptorList &requests);
    virtual CGRPMJob *principalFor(CGRPMJob *job, CResourceDescriptorBase *request);
    virtual CResourceDescriptorBase *createSource(int type);
    virtual CResourceDescriptorBase *createSink(int type);
    virtual CJobTable *tableFor(CResourceDescriptorBase *source);
    virtual void v10();
    virtual void v11();
    virtual CGRPMJob *jobForQuery(CResourceDescriptorBase *source, unsigned short application);
    void trigger() __asm__("FUN_09042e88");
    CJobTable *jobTable(CGRPMJob *job) __asm__("FUN_090465d4");
};

class CResourceRequester {
public:
    virtual void sendJobStateStatus(int job, int application, int state, int error);
};

class CQueueTrigger {
public:
    CQueueTrigger(int kind);
    ~CQueueTrigger();

private:
    int m_0[3];
};

class CTriggerMessage {
public:
    virtual ~CTriggerMessage();
    virtual void v2();
    virtual void post();
};

CTriggerMessage *createTriggerMessage(CQueueTrigger *trigger) __asm__("FUN_09042e50");

struct SJobIndexEntry {
    int id;
    CGRPMJob *job;
};

class CJobIndex {
public:
    CJobIndex();
    int count() const { return m_count; }
    int indexOf(const int &id) __asm__("FUN_09048650");
    SJobIndexEntry &at(int index) __asm__("FUN_09046da4");
    int insert(const int &id, CGRPMJob *const &job) __asm__("FUN_09049d58");
    void remove(int first, int last) __asm__("FUN_090487e8");

private:
    int m_count;
    int m_4[6];
};

class CRPMEventList {
public:
    CRPMEventList();
    int isEmpty() const { return m_count == 0; }
    CRPMEvent *&at(int index) __asm__("FUN_0805f3e4");
    CRPMEvent *get(int index) { return at(index); }
    void setAt(int index, CRPMEvent *event) __asm__("FUN_0904aa14");
    void removeLast() __asm__("FUN_0805f304");

private:
    int m_count;
    int m_4[3];
};

class CRPMEventQueue {
public:
    CRPMEventQueue();
    int count() const { return m_count; }
    void push(CRPMEvent *event) __asm__("FUN_0904ac2c");
    void removeFirst() __asm__("FUN_0904ab40");

private:
    void siftDown() __asm__("FUN_0904aa6c");
    void siftUp() __asm__("FUN_0904ab9c");

    CRPMEventList m_events;
    int m_count;
    CRPMEventCompare m_compare;
    int m_24;
};

struct SResourceManagerEntry {
    unsigned short type;
    CSyncResourceManager *manager;
};

class CResourceTypeCompare {
public:
    int operator()(const unsigned short &left, const unsigned short &right) const __asm__("FUN_0904794c");
};

class CResourceManagerMap {
public:
    CResourceManagerMap();
    int count() const { return m_count; }
    SResourceManagerEntry &at(int index) __asm__("FUN_09046d20");

private:
    int m_count;
    int m_4[6];
};

class CJobIdList {
public:
    CJobIdList();
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");
    void append(const int &id) __asm__("FUN_0806bec8");
    void remove(const int &id) __asm__("FUN_083e46ec");

private:
    int m_count;
    int m_4[3];
};

class CResourceRegistry {
public:
    virtual void registerManager(unsigned short type, CSyncResourceManager *manager);
    virtual void v1();
    virtual void v2();
    virtual void principalWaiting(CGRPMJob *job);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void jobFailed(CGRPMJob *job);
};

class CSourceManagerClient {
public:
    virtual void setClient();
};

class CResourceRequests {
public:
    virtual void releaseResource(int id, int wait);
    virtual void requestResource(CGRPMJob *job);
    virtual void releaseAll(int application);
    virtual CResourceDescriptorBase *createSource(int type);
    virtual CResourceDescriptorBase *createSink(int type);
    virtual CGRPMJob *findById(int id);
    virtual CGRPMJob *jobForQuery(CResourceDescriptorBase *source, unsigned short application);
    virtual int allocatedJobs(int type, CSyncSinkRequestList &list);
};

class CRPMTimeoutListener {
public:
    virtual void onTimeout(int id);
};

class CQueueTriggerHandler {
public:
    CQueueTriggerHandler();
    virtual ~CQueueTriggerHandler();
    virtual void onTrigger(const CQueueTrigger &trigger);
    void attach() __asm__("FUN_09042728");

private:
    int m_4[3];
};

class CRPMTimerManager;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer();

private:
    int m_4[3];
};

class CRPMTimerListener : public CHBTimerListener {
public:
    CRPMTimerListener(CRPMTimerManager *manager, int id);

private:
    CRPMTimerManager *m_manager;
    int m_id;
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

struct SRPMTimerEntry {
    int id;
    CHBTimer *timer;
};

struct SRPMTimerListenerEntry {
    SRPMTimerListenerEntry &operator=(const SRPMTimerListenerEntry &other) __asm__("FUN_0904b38c");

    int id;
    CRPMTimerListener *listener;
};

class CRPMTimerMap {
public:
    int find(const int &id) __asm__("FUN_0843fd20");
    SRPMTimerEntry &at(int index) __asm__("FUN_0843f930");
    int insert(const int &id, CHBTimer *const &timer) __asm__("FUN_084400d8");
    void remove(int first, int last) __asm__("FUN_084404fc");

private:
    int m_0[7];
};

class CRPMTimerListenerMap {
public:
    int find(const int &id) __asm__("FUN_0904b348");
    SRPMTimerListenerEntry &at(int index) __asm__("FUN_0904b06c");
    int insert(const int &id, CRPMTimerListener *const &listener) __asm__("FUN_0904b600");
    void remove(int first, int last) __asm__("FUN_0904b784");

private:
    int m_0[7];
};

class CRPMTimerManager {
public:
    CRPMTimerManager(CRPMTimeoutListener *listener);
    void start(int id, int interval) __asm__("FUN_0904b63c");
    void stop(int id) __asm__("FUN_0904b8fc");

private:
    void removeTimer(int id) __asm__("FUN_0904b7fc");

    int m_0;
    CRPMTimerMap m_timers;
    CRPMTimerListenerMap m_listeners;
    CRPMTimeoutListener *m_listener;
};

class CHBCentralResourceManager : public CResourceRegistry, public CSourceManagerClient, public CResourceRequests, public CRPMTimeoutListener, public CQueueTriggerHandler {
public:
    CHBCentralResourceManager(const char *name, int timeout);
    virtual ~CHBCentralResourceManager();
    virtual void setClient();
    virtual void releaseResource(int id, int wait) __asm__("FUN_090486a0");
    virtual void requestResource(CGRPMJob *job);
    virtual void releaseAll(int application);
    virtual CGRPMJob *findById(int id);
    virtual CGRPMJob *jobForQuery(CResourceDescriptorBase *source, unsigned short application) __asm__("FUN_09047f94");
    virtual CResourceDescriptorBase *createSource(int type);
    virtual CResourceDescriptorBase *createSink(int type);
    virtual int allocatedJobs(int type, CSyncSinkRequestList &list) __asm__("FUN_0904801c");
    virtual void onTimeout(int id) __asm__("FUN_09046c54");
    virtual void onTrigger(const CQueueTrigger &trigger);
    virtual void jobFailed(CGRPMJob *job) __asm__("FUN_090478a4");

    void setPriorityManager(CPriorityManager *priorities) __asm__("FUN_090472e4");
    void notifyApplication(CGRPMJob *job, int error) __asm__("FUN_09046694");
    void processJobError(CGRPMJob *job) __asm__("FUN_0904675c");
    void triggerManager(CSyncResourceManager *manager, CGRPMJob *job) __asm__("FUN_090467c4");
    int isValidJob(CGRPMJob *job) __asm__("FUN_090468c8");
    int subJobsAllocated(CGRPMJob *job, int *waiting) __asm__("FUN_09046a4c");
    CGRPMJob *findSubJob(CGRPMJob *job, int state) __asm__("FUN_09046b64");
    CGRPMJob *findJob(int id) __asm__("FUN_09046bdc");
    void registerJob(CGRPMJob *job) __asm__("FUN_09046df0");
    void unregisterJob(CGRPMJob *job) __asm__("FUN_09047a70");
    void postEvent(CRPMEvent *event) __asm__("FUN_09047328");
    CRPMEvent *nextEvent() __asm__("FUN_09046660");
    void createSubRequest(CResourceDescriptorBase *source, unsigned short application, CGRPMJob *parent, CGRPMJob *principal) __asm__("FUN_090473c0");
    void releaseJob(CGRPMJob *job, int wait) __asm__("FUN_09047480");
    void processAllocationFailed(CGRPMJob *job) __asm__("FUN_0904750c");
    void releaseAllJobs() __asm__("FUN_09047564");
    void processReleaseAll(unsigned short application) __asm__("FUN_090475c0");
    CSyncResourceManager *managerFor(int type) __asm__("FUN_09047c18");
    void changeOwner(CGRPMJob *job, unsigned short application) __asm__("FUN_09047c5c");
    void handleWaitingJob(CGRPMJob *job, CGRPMJobList &changed) __asm__("FUN_09047dbc");
    void processReset() __asm__("FUN_09048860");
    void forgetJob(int id) __asm__("FUN_09048980");
    void killJob(CGRPMJob *job) __asm__("FUN_090489b4");
    void handleJobReadyForDelete(CGRPMJob *job) __asm__("FUN_09048b08");
    void processModifiedJobs(CGRPMJobList &changed, CJobTable *table, int quantityChanged) __asm__("FUN_09048c0c");
    void processQuantityChange(CJobTable *table, unsigned quantity) __asm__("FUN_09049254");
    void processDeallocated(CGRPMJob *job) __asm__("FUN_0904930c");
    void processFaultyAllocation(CGRPMJob *job) __asm__("FUN_09049468");
    void processAllocated(CGRPMJob *job) __asm__("FUN_09049558");
    void processRelease(CGRPMJob *job, int wait) __asm__("FUN_09049774");
    void processRequest(CGRPMJob *job) __asm__("FUN_09049988");
    void insertJob(CGRPMJob *job) __asm__("FUN_09049d94");
    void processDeallocationFailed(CGRPMJob *job) __asm__("FUN_09049e14");
    void processQueue() __asm__("FUN_09049ef0");

private:
    int m_timeout;
    CJobIndex m_index;
    CRPMEventQueue m_queue;
    CResourceManagerMap m_managers;
    CJobIdList m_released;
    CGRPMJobList m_jobs;
    CPriorityManager *m_priorities;
    CResourceRequester *m_requester;
    CRPMTimerManager m_timers;
};

#endif
