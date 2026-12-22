/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcLocations.h"
#include "tmcScoutJobs.h"

typedef struct TmcLocationVisit {
    unsigned short *m_locations;
    unsigned short *m_flags;
    unsigned m_count;
    unsigned m_capacity;
    unsigned m_mode;
    int m_error;
} TmcLocationVisit;

enum {
    TMC_VISIT_FIRST = 2,
    TMC_VISIT_ALWAYS = 3,
    TMC_VISIT_SECOND = 8,
    TMC_VISIT_SPREAD = 12
};

typedef int (*TmcLocationVisitor)(TmcLocationVisit *visit, unsigned location, int isSpread);

int tmcVisitLocation(TmcLocationVisit *visit, int location, int isSpread) __asm__("FUN_0824ca4c");
int tmcVisitLocations(TmcScoutJob *job, int mode, int (*visitor)(TmcLocationVisit *visit, int location, int isSpread),
                      TmcLocationVisit *visit, int reverse) __asm__("FUN_0824b684");

int tmcVisitLocation(TmcLocationVisit *visit, int location, int isSpread)
{
    unsigned short *entry;
    unsigned short code;
    unsigned short flag;
    if (!visit)
        return -1;
    if (isSpread) {
        if (!(visit->m_mode & TMC_VISIT_SPREAD))
            return 0;
        visit->m_mode &= ~TMC_VISIT_SECOND;
    } else {
        if (!(visit->m_mode & TMC_VISIT_ALWAYS))
            return 0;
        visit->m_mode &= ~TMC_VISIT_FIRST;
    }
    flag = 1 << (((unsigned)location >> 16) & 7);
    code = location;
    if (location < 0)
        flag <<= 8;
    for (entry = visit->m_locations; entry < visit->m_locations + visit->m_count; entry++) {
        if (*entry == code) {
            visit->m_flags[entry - visit->m_locations] |= flag;
            return 0;
        }
    }
    if (visit->m_count >= visit->m_capacity) {
        visit->m_error = -1;
        return -1;
    }
    visit->m_locations[visit->m_count] = code;
    visit->m_flags[visit->m_count] = flag;
    visit->m_count++;
    return 0;
}

int tmcAffectedLocations(const TmcMessage *message, int mode, unsigned short *locations, unsigned short *flags,
                         int capacity, int reverse)
{
    TmcScoutJob job;
    TmcLocationVisit visit;
    visit.m_locations = locations;
    visit.m_flags = flags;
    visit.m_count = 0;
    visit.m_capacity = capacity;
    visit.m_mode = mode;
    visit.m_error = 0;
    tmcFillScoutJob(0, 0, message, &job);
    if (!(mode & TMC_VISIT_SPREAD))
        job.m_urgent = 0;
    tmcVisitLocations(&job, 2, tmcVisitLocation, &visit, reverse);
    if (visit.m_error >= 0)
        return visit.m_count;
    return visit.m_error;
}
