/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CStateNamesC1EPK10SValueNamei=0x082b66dc _ZN9CJobNamesC1EPK10SValueNamei=0x082b66ee */
#include "rgTrace.h"

extern "C" {
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");
}

struct SDbmStatus {
    int m_job;
    int m_4[55];
    int m_jobState;
    int m_228[2];
    short m_navCd;
    short m_238;
    int m_240[31];
    short m_state;
    short m_366;
    int m_368;
    int m_part;
};

struct SValueName;

class CStateNames {
public:
    CStateNames(const SValueName *names, int count);

    const char *name(int state) const __asm__("FUN_082b6734");

    const SValueName *m_names;
    int m_count;
};

class CJobNames {
public:
    CJobNames(const SValueName *names, int count);

    const char *name(int job) const __asm__("FUN_082b6700");

    const SValueName *m_names;
    int m_count;
};

extern SDbmStatus dbmStatus __asm__("d_09cb852c");
extern SDbmStatus acceptedStatus __asm__("d_09cb8704");
extern char isStatusKnown __asm__("d_09cb86a4");
extern int requestTime __asm__("d_09a32ea4");
extern int requestDelay __asm__("d_09a32ea0");
extern int jobTime __asm__("d_09a32e9c");
extern int navCdTime __asm__("d_09a32e94");
extern const SValueName stateNames[] __asm__("d_094655c8");
extern const SValueName jobNames[] __asm__("d_09465590");

extern const char s_mask[] __asm__("s_09464ac4");
extern const char s_unmask[] __asm__("s_09464ae4");
extern const char s_begin[] __asm__("s_09464b08");
extern const char s_noCaller[] __asm__("s_09464b18");
extern const char s_invoked[] __asm__("s_09464b1c");
extern const char s_job[] __asm__("s_09464b28");
extern const char s_jobState[] __asm__("s_09464b38");
extern const char s_navCd[] __asm__("s_09464b4c");
extern const char s_dbmState[] __asm__("s_09464b60");
extern const char s_part[] __asm__("s_09464b7c");
extern const char s_end[] __asm__("s_09464b90");
extern const char s_delayStarts[] __asm__("s_09464ba0");
extern const char s_changed[] __asm__("s_09464bd0");
extern const char s_delayEnds[] __asm__("s_09464c00");
extern const char s_jobStarts[] __asm__("s_09464c2c");

void readStatus(SDbmStatus *status) __asm__("FUN_08ebcaa8");
int isDefaultLocale() __asm__("FUN_082ad0b0");
int timeNow() __asm__("FUN_082ad058");
const char *navCdName(short navCd) __asm__("FUN_082b66bc");
void get_dbm_status(const char *caller) __asm__("FUN_082b6768");

void get_dbm_status(const char *caller)
{
    SDbmStatus last;
    if (isStatusKnown)
        memcpy(&last, &dbmStatus, sizeof(last));
    else
        memset(&last, 0, sizeof(last));
    isStatusKnown = 1;
    readStatus(&dbmStatus);
    if (dbmStatus.m_navCd && !last.m_navCd && !isDefaultLocale() && !requestTime)
        requestTime = timeNow();
    if (requestTime) {
        if (timeNow() - requestTime <= 999 && dbmStatus.m_navCd) {
            rgTrace(&traceInfo, s_mask);
            dbmStatus.m_navCd = 0;
        } else {
            rgTrace(&traceInfo, s_unmask);
            requestTime = 0;
        }
    }
    if (!dbmStatus.m_navCd)
        navCdTime = -1;
    if (last.m_state != dbmStatus.m_state || last.m_jobState != dbmStatus.m_jobState || last.m_navCd != dbmStatus.m_navCd
        || last.m_job != dbmStatus.m_job || last.m_part != dbmStatus.m_part) {
        CStateNames stateList(stateNames, 6);
        CJobNames jobList(jobNames, 7);
        const CStateNames &states = stateList;
        const CJobNames &jobs = jobList;
        rgTrace(&traceInfo, s_begin);
        rgTrace(&traceInfo, s_invoked, caller ? caller : s_noCaller);
        rgTrace(&traceInfo, s_job, jobs.name(last.m_job), jobs.name(dbmStatus.m_job));
        rgTrace(&traceInfo, s_jobState, states.name(last.m_jobState), states.name(dbmStatus.m_jobState));
        rgTrace(&traceInfo, s_navCd, navCdName(last.m_navCd), navCdName(dbmStatus.m_navCd));
        rgTrace(&traceInfo, s_dbmState, last.m_state, dbmStatus.m_state);
        rgTrace(&traceInfo, s_part, last.m_part, dbmStatus.m_part);
        rgTrace(&traceInfo, s_end);
    }
    if (!dbmStatus.m_navCd && last.m_navCd) {
        if (dbmStatus.m_part == acceptedStatus.m_part) {
            rgTrace(&traceInfo, s_delayStarts, caller ? caller : s_noCaller);
            requestDelay = timeNow();
        } else {
            requestDelay = 0;
            rgTrace(&traceInfo, s_changed, caller ? caller : s_noCaller, acceptedStatus.m_part, dbmStatus.m_part);
        }
    } else if (requestDelay && timeNow() - requestDelay > 1000) {
        requestDelay = 0;
        rgTrace(&traceInfo, s_delayEnds, caller ? caller : s_noCaller);
    }
    if (dbmStatus.m_job != last.m_job && dbmStatus.m_job) {
        jobTime = timeNow();
        rgTrace(&traceInfo, s_jobStarts, jobTime);
    }
}
