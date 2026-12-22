#ifndef CGRPMJOB_H
#define CGRPMJOB_H

#include "CHBTrace.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum EJobState {
    JOB_NONE,
    JOB_NEW,
    JOB_WAITING,
    JOB_RESERVED,
    JOB_WAITING_SHADOWS,
    JOB_ALLOCATE,
    JOB_ALLOCATED,
    JOB_REVOKED,
    JOB_DEALLOCATE,
    JOB_DEALLOCATE_WAITING,
    JOB_ALLOCATING,
    JOB_DEALLOCATING,
    JOB_DEALLOCATING_WAITING
};

class CGRPMJob;

class CResourceDescriptorBase {
public:
    virtual ~CResourceDescriptorBase();
    virtual int type();
    virtual int quantity();
    virtual int parse(const unsigned char *data, unsigned size);
    virtual void v5();
    virtual int matches(CResourceDescriptorBase *other);
    virtual void dump();
    int isEquivalentTo(CResourceDescriptorBase *other) __asm__("FUN_09043550");
};

class CPointerList {
public:
    CPointerList();
    ~CPointerList();
    int count() const { return m_count; }
    int isEmpty() const { return m_count == 0; }
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_4[3];
};

class CGRPMJobList : public CPointerList {
public:
    CGRPMJobList();
    CGRPMJobList(const CGRPMJobList &other);
    CGRPMJobList &operator=(const CGRPMJobList &other) __asm__("FUN_0842bea0");
    CGRPMJob *&at(int index) __asm__("FUN_0805f3e4");
    CGRPMJob *&operator[](int index) __asm__("FUN_0807193c");
    int indexOf(CGRPMJob *const &job) __asm__("FUN_0807be4c");
    void push(CGRPMJob *const &job) __asm__("FUN_0805f580");
    void resize(int count, CGRPMJob *const &job) __asm__("FUN_080774b0");
    void insert(int index, CGRPMJob *job) __asm__("FUN_090441cc");
    void pushUnique(CGRPMJob *job)
    {
        if (indexOf((CGRPMJob *)job) == -1)
            push((CGRPMJob *)job);
    }
};

class CGRPMJob {
    friend class CShadowPriorityCompare;

public:
    CGRPMJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable, CGRPMJobList *jobs, CGRPMJob *parent);
    ~CGRPMJob();
    static CGRPMJob *createJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable) __asm__("FUN_090458a4");
    static CGRPMJob *createShadowedSubJob(CResourceDescriptorBase *source, unsigned short application, int waitable, CGRPMJob *parent, CGRPMJob *principal) __asm__("FUN_09045ec8");
    static CGRPMJob *createSubJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable, CGRPMJob *parent) __asm__("FUN_09046044");
    int id() const __asm__("FUN_090455c0");
    int state() const __asm__("FUN_090455e0");
    CGRPMJob *parent() const __asm__("FUN_090455f0");
    CGRPMJob *root() const __asm__("FUN_09045600");
    CGRPMJob *topJob() const __asm__("FUN_0904563c");
    unsigned priority() const __asm__("FUN_09045678");
    unsigned short application() const __asm__("FUN_09045710");
    CResourceDescriptorBase *sink() const __asm__("FUN_090455d0");
    CResourceDescriptorBase *source() const __asm__("FUN_0904572c");
    int isWaitable() const __asm__("FUN_0904573c");
    void setPriority(int priority) __asm__("FUN_0904574c");
    CGRPMJobList &jobs() __asm__("FUN_0904580c");
    void setState(int state) __asm__("FUN_09045914");
    int isAllocated() const __asm__("FUN_09043b4c");
    int isPrincipal() const __asm__("FUN_09043b62");
    int isShadow() const __asm__("FUN_09042710");
    CGRPMJob *principal() const __asm__("FUN_09033b9c");
    CGRPMJob *self() __asm__("FUN_09045522");
    void setApplication(unsigned short application, int detach) __asm__("FUN_090461d0");
    void detachFromPrincipal() __asm__("FUN_09046204");
    CGRPMJob *activeShadow() __asm__("FUN_09045c34");
    int shadowPosition(CGRPMJob *job) __asm__("FUN_09045cb4");
    void removeFromParent() __asm__("FUN_090460f8");
    int promoteShadow(int sort) __asm__("FUN_090463f0");
    void becomePrincipal() __asm__("FUN_090462c0");

private:
    CResourceDescriptorBase *m_sink;
    CGRPMJobList *m_jobs;
    CGRPMJob *m_parent;
    int m_id;
    int m_state;
    unsigned short m_application;
    CResourceDescriptorBase *m_source;
    unsigned m_priority;
    int m_waitable;
    CGRPMJob *m_principal;
    CGRPMJobList *m_shadows;
};

#endif
