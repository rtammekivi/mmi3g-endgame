#ifndef HBSYSTIME_H
#define HBSYSTIME_H

#include "qnx.h"

typedef struct {
    short sMajorVersion;
    short sMinorVersion;
    volatile time_t tOffset;
    long reserved[2];
} HBSysTimeShm;

extern const short HBSysTimeMajorVersion;
extern const short HBSysTimeMinorVersion;
extern const char sHBSysTimePath2ShmObj[];

void hbsystime_deinit(void);
int isShmVersionCompatible(void);
int isShmInitialized(void);
time_t hb_time(time_t *tloc);
int hb_clock_gettime(struct timespec *tp);
void hb_tzset(void);

#endif
