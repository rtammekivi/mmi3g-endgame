#ifndef CRPMEVENT_H
#define CRPMEVENT_H

#include "CGRPMJob.h"

#pragma interface

enum ERPMEventType {
    RPM_REQUEST_RESOURCE = 1,
    RPM_RELEASE_RESOURCE,
    RPM_ALLOCATED,
    RPM_ALLOCATION_FAULTY,
    RPM_DEALLOCATED,
    RPM_ALLOCATION_FAILED,
    RPM_DEALLOCATION_FAILED,
    RPM_QUANTITY_CHANGED,
    RPM_RESET,
    RPM_RELEASE_ALL,
    RPM_JOB_ERROR
};

class CRPMEvent {
public:
    CRPMEvent();
    CRPMEvent(const CRPMEvent &other);
    virtual ~CRPMEvent();
    int priority() const __asm__("FUN_0904ce38");
    unsigned short application() const __asm__("FUN_0904ce48");
    int jobId() const __asm__("FUN_0904ce5c");
    int type() const __asm__("FUN_0904ce6c");
    unsigned long long sequence() const __asm__("FUN_0904cf48");
    void setApplication(unsigned short application) __asm__("FUN_0904cefc");
    void setPriority(int priority) __asm__("FUN_0904cf5a");
    void setJobId(int id) __asm__("FUN_0904cf6a");
    void setType(int type) __asm__("FUN_0904cf7a");

private:
    unsigned long long nextSequence() __asm__("FUN_0904cd34");

    int m_priority;
    unsigned short m_application;
    int m_jobId;
    int m_type;
    unsigned long long m_sequence;
};

class CRPMEventCompare {
public:
    int operator()(CRPMEvent *const &left, CRPMEvent *const &right) const __asm__("FUN_0904cfa8");
};

class CRPMRequestResource : public CRPMEvent {
public:
    CRPMRequestResource(CGRPMJob *job, int priority);
    virtual ~CRPMRequestResource();
};

class CRPMReleaseResource : public CRPMEvent {
public:
    CRPMReleaseResource(CGRPMJob *job, int wait);
    CRPMReleaseResource(CGRPMJob *job, int wait, int priority);
    virtual ~CRPMReleaseResource();
    int wait() const __asm__("FUN_09046604");

private:
    int m_wait;
};

class CRPMJobError : public CRPMEvent {
public:
    CRPMJobError(CGRPMJob *job);
    virtual ~CRPMJobError();
};

class CJobTable;

class CRPMQuantityChanged : public CRPMEvent {
public:
    virtual ~CRPMQuantityChanged();
    CJobTable *table() const __asm__("FUN_09046624");
    int quantity() const __asm__("FUN_09046614");

private:
    CJobTable *m_table;
    int m_quantity;
};

#endif
