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

typedef int (*TmcLocationVisitor)(TmcLocationVisit *visit, int location, int distance, int position, int event,
                                  int length, int isSpread);

int tmcVisitLocation(TmcLocationVisit *visit, int location, int distance, int position, int event, int length,
                     int isSpread) __asm__("FUN_0824ca4c");
void tmcVisitLocations(TmcScoutJob *job, int mode, TmcLocationVisitor visitor, TmcLocationVisit *visit, int reverse)
    __asm__("FUN_0824b684");

static __inline__ int isEqual(const int left, const int right)
{
    return left == right;
}

static __inline__ int isSet(const int value)
{
    return value;
}

int tmcVisitLocation(TmcLocationVisit *visit, int location, int distance, int position, int event, int length,
                     int isSpread)
{
    unsigned mode;
    unsigned short *start;
    unsigned short *end;
    unsigned short *entry;
    unsigned short code;
    unsigned short flag;
    if (!visit)
        return -1;
    mode = visit->m_mode;
    if (isSpread) {
        if (!(mode & TMC_VISIT_SPREAD))
            return 0;
        visit->m_mode = mode & ~TMC_VISIT_SECOND;
    } else {
        if (!isSet(mode & TMC_VISIT_ALWAYS))
            return 0;
        visit->m_mode = mode & ~TMC_VISIT_FIRST;
    }
    code = location;
    entry = visit->m_locations;
    start = entry;
    end = entry + visit->m_count;
    flag = 1 << (((unsigned)location >> 16) & 7);
    if (location < 0)
        flag <<= 8;
    for (; entry < end; entry++) {
        if (isEqual(code, *entry)) {
            visit->m_flags[entry - start] |= flag;
            return 0;
        }
    }
    if (visit->m_count >= visit->m_capacity) {
        visit->m_error = -1;
        return -1;
    }
    *end = code;
    visit->m_flags[visit->m_count++] = flag;
    return 0;
}

int tmcAffectedLocations(const TmcMessage *message, int mode, unsigned short *locations, unsigned short *flags,
                         int capacity, int reverse)
{
    TmcScoutJob job;
    TmcLocationVisit visit;
    visit.m_capacity = capacity;
    visit.m_count = 0;
    visit.m_error = 0;
    visit.m_locations = locations;
    visit.m_flags = flags;
    visit.m_mode = mode;
    tmcFillScoutJob(0, 0, message, &job);
    if (!(mode & TMC_VISIT_SPREAD))
        job.m_urgent = 0;
    tmcVisitLocations(&job, 2, tmcVisitLocation, &visit, reverse);
    if (visit.m_error >= 0)
        return visit.m_count;
    return visit.m_error;
}
