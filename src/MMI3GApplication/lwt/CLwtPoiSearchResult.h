#ifndef CLWTPOISEARCHRESULT_H
#define CLWTPOISEARCHRESULT_H

#pragma interface

#include "CISLitText.h"
#include "lwtPosition.h"

class CISLitDatabaseIterator;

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
    enum { NameSize = 128, DetailSize = 384 };

    CLwtPoiResultEntry();
    void set(const SLwtPosition &position, const CISLitLocation &location, const char *name, const char *details, int type, int number, int index, short language)
        __asm__("FUN_08f1fd34");
    void setType(int index, int type, int number)
    {
        m_index = index;
        m_type = type;
        m_number = number;
    }
    void setName(const char *name) __asm__("FUN_08f1fe90");
    void load(CISLitDatabaseIterator *iterator, int isNumbered) __asm__("FUN_08f1feac");

    SLwtPosition m_position;
    char m_name[NameSize];
    char m_details[DetailSize];
    int m_index;
    short m_language;
    int m_type;
    int m_number;
    CISLitLocation m_location;
    int m_kind;
    int m_elementAmount;
    char m_text[80];
    int m_636[12];
    int m_hasDetails;
    int m_distance;
    int m_692;
    int m_696;
    int m_700;
    int m_704;
};

class CLwtPoiResultList {
public:
    CLwtPoiResultList(CLwtPoiResultEntry *entries, CLwtPoiResultEntry **sorted, unsigned short capacity, unsigned short amount);
    ~CLwtPoiResultList();
    unsigned short allocate(unsigned amount) __asm__("FUN_08f2b820");
    void sort() __asm__("FUN_08f2be60");
    void setIterator(CISLitDatabaseIterator *iterator) __asm__("FUN_08f1c5d0");
    unsigned short getAmount() const __asm__("FUN_08f16fd8");
    CLwtPoiResultEntry *getEntries() const __asm__("FUN_08f16fb8");
    CLwtPoiResultEntry **getSortedEntries() const __asm__("FUN_08f16fc8");
    int isFull() const __asm__("FUN_08f1c5e0");
    short select(const char *text, int mode) __asm__("FUN_08f2c37c");

    CLwtPoiResultEntry *m_entries;
    CLwtPoiResultEntry **m_sorted;
    unsigned short m_capacity;
    unsigned short m_amount;
    int m_values[5];
    CISLitDatabaseIterator *m_iterator;
    int m_isAllocated;
};

class CLwtPoiResultHandle {
public:
    enum State { StateFailed = 0, StateSearching = 1, StateFinished = 2, StateCancelled = 3 };

    CLwtPoiResultHandle(State state);
    CLwtPoiResultHandle(CLwtPoiResultList *list, State state, int isMore, unsigned short amount);
    CLwtPoiResultList *getList() const __asm__("FUN_08f16fec");
    int getState() const __asm__("FUN_08f16ffc");

    CLwtPoiResultList *m_list;
    State m_state;
    int m_isMore;
    unsigned short m_amount;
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
