#ifndef MMILIBRARY_H
#define MMILIBRARY_H

#include "../kdv/kdvData.h"

struct STraceChannel;

struct SMmiSegment {
    SKdvPoint m_first;
    int m_unknown12;
    SKdvPoint m_last;
    int m_unknown28[10];
};

struct SMmiArea {
    SKdvPoint m_point;
    int m_unknown12[2];
    char m_unknown20;
    unsigned char m_wayCount;
};

struct SMmiVector {
    SKdvPoint m_first;
    unsigned m_way;
    SKdvPoint m_last;
    int m_unknown28[10];
};

struct SMmiVectorIterator {
    int m_unknown0[17];
};

typedef int (*SNameFilter)(unsigned name);

enum { NO_NAME = 0x3ffff, NO_DISTANCE = 0x7fffffff };

extern STraceChannel traceMmiWarning __asm__("d_09d2aa58");
extern STraceChannel traceMmiError __asm__("d_09d2aa68");
extern STraceChannel traceMmiParameter __asm__("d_09d2aa88");
extern const char s_mmiLibrary[] __asm__("s_098a1a80");
extern const SKdvPoint noPoint __asm__("d_0943586c");

int firstVector(SMmiVectorIterator *iterator, SMmiVector *vector, int kind) __asm__("FUN_08272024");
int nextVector(SMmiVectorIterator *iterator, SMmiVector *vector) __asm__("FUN_08271dbc");
void mmiTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int isNameId(unsigned name) __asm__("FUN_08282790");
int readNameText(unsigned name, char *text, int size) __asm__("FUN_08279acc");
int readSegmentShape(unsigned way, int direction, SMmiSegment *segment) __asm__("FUN_082731a4");
int pointDistance(const SKdvPoint *first, const SKdvPoint *second) __asm__("FUN_0827c6ac");
int nearestOnSegment(const SKdvPoint *first, const SKdvPoint *last, const SKdvPoint *point, SKdvPoint *nearest)
    __asm__("FUN_08ed8e64");
int positionInArea(SKdvPoint *point, unsigned *way, const SMmiArea *area) __asm__("FUN_08ed8bbc");
int findVector(SKdvPoint *point, unsigned *way, int kind, int value) __asm__("FUN_08ed8d24");

#endif
