#ifndef CLWTNAMELIST_H
#define CLWTNAMELIST_H

#pragma interface

#include "CLwtTextQuery.h"

class CISLitDecodeTree;

struct SLwtNameLocation {
    SLwtNameLocation();

    int m_block;
    short m_index;
};

struct SLwtNameResult {
    SLwtNameResult();

    char m_name[120];
    char m_phoneme[240];
    int m_first[2];
    SLwtNameLocation m_location;
    int m_376[12];
};

class CLwtNameList {
public:
    enum { ResultAmount = 31, NextAmount = 10, PageSize = 30 };

    CLwtNameList();
    virtual ~CLwtNameList();

    void reset() __asm__("FUN_08f1f4a0");
    void searchAll(CISLitColumns *columns, unsigned amount) __asm__("FUN_08f1f5a0");
    int isMatching(const char *text, const char *name, unsigned short length) __asm__("FUN_08f1f6b4");
    unsigned searchForward(unsigned amount, int isStored, int *isFinished, int isIncluded) __asm__("FUN_08f1f704");
    unsigned searchBackward(unsigned amount, int isStored, int isIncluded) __asm__("FUN_08f1f834");
    int getHasNext() const __asm__("FUN_08f1e6f8");
    int getHasPrevious() const __asm__("FUN_08f1e70c");
    int getNext(SLwtNameResult *result) __asm__("FUN_08f1f9e8");
    int openName(const CISLitColumns *columns) __asm__("FUN_08f1fa60");
    void search(CISLitColumns *columns, unsigned amount, int isBackward, void *query, const char *name) __asm__("FUN_08f1fbcc");

private:
    CLwtColumns m_columns;
    CISLitDecodeTree *m_tree;
    int m_4444;
    unsigned m_amount;
    int m_isBackward;
    int m_total;
    int m_isExact;
    SLwtNameLocation m_location;
    unsigned m_position;
    int m_isReverse;
    int m_hasNext;
    int m_hasPrevious;
    const char *m_name;
    unsigned short m_length;
    void *m_query;
    SLwtNameResult m_results[ResultAmount];
    SLwtNameResult m_nextResults[NextAmount];
};

#endif
