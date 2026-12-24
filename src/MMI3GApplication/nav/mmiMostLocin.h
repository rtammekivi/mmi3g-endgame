#ifndef MMIMOSTLOCIN_H
#define MMIMOSTLOCIN_H

#include "mmiMostOrder.h"

struct SMostLocin;

typedef struct SMostLocin {
    char m_0[24];
    int *m_ids;
    int m_28;
    int m_amount;
    int m_current;
    int m_list;
    char m_44[20];
    const void *m_names;
    char m_68[20];
    void *m_filter;
    int m_92;
    int (*m_expand)(struct SMostLocin *locin, int id, char *text, int size);
    int m_100;
    int m_104;
} SMostLocin;

int mostInitLocin(const SMostLocation *location, const void *names, SMostLocin *locin, int mode) __asm__("FUN_08ef74a8");
int mostCloseLocin(SMostLocin *locin) __asm__("FUN_08ef771c");

#endif
