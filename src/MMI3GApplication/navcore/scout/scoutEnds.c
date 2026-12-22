/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "../tmc/tmcJobs.h"

typedef struct ScoutPosition {
    int m_x;
    int m_y;
    int m_height;
} ScoutPosition;

typedef struct ScoutStartLink {
    int m_reserved0[4];
    ScoutPosition m_position;
} ScoutStartLink;

typedef struct ScoutTargetLink {
    ScoutPosition m_position;
    int m_reserved12;
} ScoutTargetLink;

enum { SCOUT_ERROR_START = 3, SCOUT_ERROR_TARGET = 4 };

extern char s_isQuiet __asm__("d_09c43e7b");
extern int s_targetRange __asm__("d_09c43e84");
extern char s_isTargetReverse __asm__("d_09c43e88");
extern unsigned s_targetLink __asm__("d_09c43e8c");
extern ScoutPosition s_targetPosition __asm__("d_09c43e90");
extern ScoutTargetLink s_targetData __asm__("d_09c43e9c");
extern int s_targetArea[] __asm__("d_09c43eac");
extern char s_isStartReverse __asm__("d_09c43ee0");
extern unsigned s_startLink __asm__("d_09c43ee4");
extern ScoutPosition s_startPosition __asm__("d_09c43ee8");
extern ScoutStartLink s_startData __asm__("d_09c43ef4");
extern TmcTraceChannel scoutTraceInfo __asm__("d_09c41614");
extern TmcTraceChannel navTraceError __asm__("d_09a5b6a4");
extern int s_errorContext[] __asm__("d_09c42608");
extern const char s_start[] __asm__("s_09427b00");
extern const char s_target[] __asm__("s_09427b14");
extern const char s_targetError[] __asm__("s_09427b28");

void longjmp(int *context, int error) __asm__("FUN_08049cac");
int readStartLink(unsigned link, int isReverse, ScoutStartLink *data) __asm__("FUN_082731bc");
int readTargetLink(unsigned link, int isReverse, ScoutTargetLink *data) __asm__("FUN_082731a4");
void findArea(const ScoutPosition *position, int *area) __asm__("FUN_0827c3d8");
void measureRange(const ScoutPosition *from, const ScoutPosition *to, int *range, int *angle) __asm__("FUN_0827c708");
void scoutSetStart(unsigned link) __asm__("FUN_08248eb4");
void scoutSetTarget(unsigned link) __asm__("FUN_08248f44");

void scoutSetStart(unsigned link)
{
    s_startLink = link & 0xffff7ffe;
    s_isStartReverse = link & 1;
    if (!s_isQuiet)
        tmcTrace(&scoutTraceInfo, s_start, s_startLink, s_isStartReverse);
    if (readStartLink(s_startLink, s_isStartReverse, &s_startData) != 0)
        longjmp(s_errorContext, SCOUT_ERROR_START);
    s_startPosition = s_startData.m_position;
}

void scoutSetTarget(unsigned link)
{
    int angle;
    s_targetLink = link & 0xffff7ffe;
    s_isTargetReverse = link & 1;
    if (!s_isQuiet)
        tmcTrace(&scoutTraceInfo, s_target, s_targetLink, s_isTargetReverse);
    if (readTargetLink(s_targetLink, s_isTargetReverse, &s_targetData) != 0) {
        tmcTrace(&navTraceError, s_targetError, 1, 80, s_targetLink, (unsigned char)s_isTargetReverse);
        longjmp(s_errorContext, SCOUT_ERROR_TARGET);
    }
    s_targetPosition = s_targetData.m_position;
    findArea(&s_targetPosition, s_targetArea);
    measureRange(&s_startPosition, &s_targetPosition, &s_targetRange, &angle);
}
