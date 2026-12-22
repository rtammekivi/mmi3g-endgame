#ifndef TMCSCOUTJOBS_H
#define TMCSCOUTJOBS_H

#include "tmcMessage.h"

typedef struct TmcScoutEvent {
    unsigned m_length : 20;
    unsigned m_code : 12;
    unsigned m_kind : 5;
    unsigned m_quantifier : 15;
    unsigned m_reserved20 : 12;
} TmcScoutEvent;


typedef struct TmcScoutJob {
    char m_type;
    int m_handle;
    union {
        int m_argument;
        struct {
            unsigned m_location : 16;
            unsigned m_diversion : 1;
            unsigned m_countryCode : 4;
            unsigned m_tableNumber : 6;
            unsigned m_duration : 5;
        };
    };
    unsigned m_urgent : 1;
    unsigned m_xUrgent : 1;
    unsigned m_spoken : 1;
    unsigned m_lastEvent : 2;
    unsigned m_reserved5 : 27;
    TmcScoutEvent m_events[4];
} TmcScoutJob;

enum {
    TMC_SCOUT_JOBS = 250,
    TMC_SCOUT_ADD = 1,
    TMC_SCOUT_REMOVE = 2,
    TMC_SCOUT_CHANGE = 3,
    TMC_SCOUT_VALUE = 4
};

void tmcFillScoutJob(int type, int handle, const TmcMessage *message, TmcScoutJob *job) __asm__("FUN_0824b168");
int tmcAddScoutJob(int type, int handle, const TmcMessage *message, int argument) __asm__("FUN_0824b354");
int tmcScoutChanged(int isSelected, int oldHandle, int handle, const TmcMessage *message, const TmcMessage *changed)
    __asm__("FUN_0824b4bc");
int tmcAddScoutValue(int argument) __asm__("FUN_0824b544");
int tmcIsDelayClass(unsigned eventClass) __asm__("FUN_0824b568");
unsigned tmcPaceOfSpeed(unsigned speed) __asm__("FUN_0824b5a4");
int tmcClassSpeed(int eventClass) __asm__("FUN_0824b5e4");
int tmcClassPace(int eventClass) __asm__("FUN_0824b63c");
int tmcIsRampClass(int eventClass) __asm__("FUN_0824b66c");

#endif
