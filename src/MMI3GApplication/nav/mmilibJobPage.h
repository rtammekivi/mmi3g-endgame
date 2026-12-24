#ifndef MMILIBJOBPAGE_H
#define MMILIBJOBPAGE_H

#include "mmiMost.h"

typedef struct SMostJobPage SMostJobPage;
struct SMostJobPage {
    short m_kind;
    short m_event;
    char m_text[16];
    char m_job[16];
    int m_state;
    int m_value;
};

int showDetail(void *owner, const SMostJobPage *page) __asm__("FUN_0938d238");

#endif
