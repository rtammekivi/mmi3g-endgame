#ifndef TMCROUTEDELAY_H
#define TMCROUTEDELAY_H

#ifdef __cplusplus
#include "CTmcScoutTree.h"
#endif

typedef struct TmcMutex {
    int m_data[2];
} TmcMutex;

typedef struct TmcDelayTotals {
    int m_delay;
    int m_data[2];
} TmcDelayTotals;

typedef struct TmcRoute {
    int m_data[222];
} TmcRoute;

typedef struct TmcRouteDelays {
    int m_route;
    int m_count;
    int m_version;
    TmcDelayTotals m_totals;
    TmcMutex m_mutex;
    char m_isValid;
} TmcRouteDelays;

typedef struct TmcDelayRequest {
    int m_reserved0;
    int m_route;
} TmcDelayRequest;

#ifdef __cplusplus
void tmcTraceDelay(const TmcTreeNode *node, const char *text) __asm__("FUN_0824ad1c");
int tmcAddDelay(CTmcScoutTree *tree, unsigned key, unsigned message, unsigned speed, int delay, int length, int unique)
    __asm__("FUN_0824ade4");
int tmcRemoveDelay(CTmcScoutTree *tree, unsigned key, unsigned message, unsigned speed, int delay, int length, int exact)
    __asm__("FUN_0824aec0");
#endif
int tmcLockDelays(int timeout) __asm__("FUN_0824af9c");
int tmcUnlockDelays(int timeout) __asm__("FUN_0824aff4");
int tmcHasDelays() __asm__("FUN_0824b12c");
int tmcInitialiseDelays(int isStarting, int version) __asm__("FUN_0824cbac");
int tmcDelayAt(int passed, unsigned key, int *length) __asm__("FUN_0824cce0");
int tmcDelayOver(int passed, int length, unsigned key) __asm__("FUN_0824cdd8");
void tmcAddLinkDelay(unsigned link, int length, TmcDelayTotals *totals, int isPassed) __asm__("FUN_0824cecc");
int tmcSumDelays(const TmcRoute *route, TmcRouteDelays *delays, TmcDelayTotals *totals, int mode) __asm__("FUN_0824d02c");
int tmcRouteDelay(const TmcRoute *route, TmcRouteDelays *delays, int mode) __asm__("FUN_0824d30c");
int tmcDelaysChanged(const TmcDelayRequest *request) __asm__("FUN_0824d38c");
int tmcReadDelays(const TmcRoute *route, TmcDelayTotals *totals) __asm__("FUN_0824d440");

#endif
