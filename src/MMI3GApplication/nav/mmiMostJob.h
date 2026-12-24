#ifndef MMIMOSTJOB_H
#define MMIMOSTJOB_H

#include "mmiMostOrder.h"

typedef struct SMostJob {
    char m_0[28];
    short m_area;
    short m_areas[16];
    STmcPosition m_position;
    int m_hasPosition;
    short m_80;
    int m_84;
    int m_88;
    char m_92[40];
} SMostJob;

extern int jobQueue[] __asm__("d_09d94d18");

void initJob(SMostJob *job, SMostOwner *owner, SMostEvent *event, const char *name, int kind, int priority)
    __asm__("FUN_093901f4");
int startJob(int *queue, const SMostJob *job) __asm__("FUN_09390308");
int getCurrentArea(void) __asm__("FUN_09390b28");

#endif
