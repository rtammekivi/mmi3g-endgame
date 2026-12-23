#ifndef TMCPRIORITYLIST_H
#define TMCPRIORITYLIST_H

enum { MAX_REQUESTS = 16 };

struct STmcTableRequest {
    short m_country;
    short m_table;
    int m_parts;
};

struct STmcPriorityList {
    unsigned int m_count;
    STmcTableRequest m_requests[MAX_REQUESTS];
};

int getFirstTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
    __asm__("FUN_08ea9f30");
int getLastTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
    __asm__("FUN_08ea9f80");
int getNextTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
    __asm__("FUN_08ea9fd8");
int getPreviousTable(const STmcPriorityList *list, unsigned int *index, STmcTableRequest *request)
    __asm__("FUN_08eaa03c");
int isPriorityListEmpty(const STmcPriorityList *list) __asm__("FUN_08eaa0a8");
int isLastTable(const STmcPriorityList *list, const unsigned int *index) __asm__("FUN_08eaa0e0");
int hasTable(const STmcPriorityList *list, int country, int table, int parts) __asm__("FUN_08eaa124");
int dbmJobAdd(STmcPriorityList *list, const STmcTableRequest *request) __asm__("FUN_08eaa2dc");
void initPriorityList(STmcPriorityList *list) __asm__("FUN_08eaa338");
unsigned int dbmJobCount(const STmcPriorityList *list) __asm__("FUN_08eaa1de");
int getTablePosition(const unsigned int *index) __asm__("FUN_08eaa1c8");
void initTableIndex(unsigned int *index) __asm__("FUN_08eaa3bc");

#endif
