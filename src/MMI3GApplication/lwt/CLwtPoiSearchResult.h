#ifndef CLWTPOISEARCHRESULT_H
#define CLWTPOISEARCHRESULT_H

#pragma interface

#include "lwtPosition.h"

struct CLwtPoiItem {
    enum { NameSize = 512 };

    SLwtPosition m_position;
    char m_name[NameSize];
    unsigned m_distance;
    short m_direction;
    int m_identifier;
    int m_reserved[3];
    int m_category;
    int m_icon;
};

struct CLwtPoiResultEntry {
    char m_values[708];
};

class CLwtPoiResultList {
public:
    unsigned short getAmount() const __asm__("FUN_08f16fd8");
    CLwtPoiResultEntry *getEntries() const __asm__("FUN_08f16fb8");
    CLwtPoiResultEntry **getSortedEntries() const __asm__("FUN_08f16fc8");
    short select(const char *text, int mode) __asm__("FUN_08f2c37c");
};

class CLwtPoiResultHandle {
public:
    enum State { StateFailed = 0, StateSearching = 1, StateFinished = 2, StateCancelled = 3 };

    CLwtPoiResultList *getList() const __asm__("FUN_08f16fec");
    int getState() const __asm__("FUN_08f16ffc");

    CLwtPoiResultList *m_list;
    int m_state;
};

class CLwtPoiSearchResult {
public:
    enum { NotFound = -1 };

    CLwtPoiSearchResult(CLwtPoiResultList *list);
    ~CLwtPoiSearchResult();
    int select(const char *text, short first, int mode) __asm__("FUN_08f22100");

    CLwtPoiResultEntry *getNext() __asm__("FUN_08f18b4c");
    CLwtPoiResultEntry *getPrevious() __asm__("FUN_08f18bac");
    void moveToFirst() __asm__("FUN_08f18c0c");
    void moveToLast() __asm__("FUN_08f18c24");

    int m_reserved;
    CLwtPoiResultList *m_list;
    short m_first;
    short m_selected;
    short m_result;
    int m_mode;
};

#endif
