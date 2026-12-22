#ifndef CJOBTABLE_H
#define CJOBTABLE_H

#include "CGRPMJob.h"
#include "CPriorityManager.h"

extern const unsigned short invalidApplication __asm__("d_099828ec");

class CJobPriorityCompare {
public:
    int compare(CGRPMJob *left, CGRPMJob *right) __asm__("FUN_090456bc");
    int isLess(CGRPMJob *left, CGRPMJob *right) { return compare(left, right) < 0; }
};

extern CJobPriorityCompare jobPriorityCompare __asm__("d_09d7da6a");

int insertPosition(CGRPMJob *job, CGRPMJobList &jobs, CJobPriorityCompare &compare) __asm__("FUN_09043f04");

class CJobTable {
public:
    void dump() __asm__("FUN_09043b78");
    unsigned available() __asm__("FUN_09043b86");
    unsigned quantityOf(CGRPMJob *job, int effective) __asm__("FUN_09043b98");
    void returnToQueue(CGRPMJob *job) __asm__("FUN_09043c28");
    int positionOf(CGRPMJob *job) __asm__("FUN_09043d24");
    unsigned revokingQuantity() __asm__("FUN_09043da0");
    unsigned allocatedQuantity() __asm__("FUN_09043e10");
    unsigned totalQuantity() __asm__("FUN_09043e80");
    int isIdle() __asm__("FUN_09043ed4");
    CGRPMJobList activeJobs() __asm__("FUN_09043f80");
    CGRPMJobList deallocations(int count) __asm__("FUN_09044058");
    CGRPMJobList allocations(int count) __asm__("FUN_0904412c");
    void reset() __asm__("FUN_090452b4");
    int doSetJobState(int index, int state) __asm__("FUN_090441ec");
    unsigned doRevoc(int index, CGRPMJobList &changed, int *revoked, int force) __asm__("FUN_09044380");
    int checkForRevoc(CGRPMJobList &changed) __asm__("FUN_0904454c");
    int checkForReserv(CGRPMJobList &changed) __asm__("FUN_090447e8");
    int setTotAvailQuant(unsigned quantity, CGRPMJobList &changed) __asm__("FUN_090449a0");
    int changeJobOwner(CGRPMJob *job, unsigned short application, CPriorityManager *priorities, CGRPMJobList &changed) __asm__("FUN_09044b0c");
    int checkAfterIns(int index, CGRPMJobList &changed) __asm__("FUN_09044c18");
    int setJobState(CGRPMJob *job, int state, CGRPMJobList &changed) __asm__("FUN_09044d8c");
    int insJob(CGRPMJob *job, CPriorityManager *priorities, CGRPMJobList &changed) __asm__("FUN_09044e9c");
    int relJob(CGRPMJob *job, CGRPMJobList &changed, int keep, int *revoked) __asm__("FUN_09044fac");

private:
    int m_0;
    CGRPMJobList m_jobs;
    unsigned m_available;
    unsigned m_reserved;
    unsigned m_revoking;
    unsigned m_passed;
    int m_shadowMode;
    int m_order;
    int m_revokeMode;
};

#endif
