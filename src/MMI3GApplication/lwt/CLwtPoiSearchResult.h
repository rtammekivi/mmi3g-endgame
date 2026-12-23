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
    CLwtPoiResultEntry(const SLwtPosition &position, const CISLitLocation &location, int type, int number, int distance, short direction);
    CLwtPoiResultEntry(const SLwtPosition &position, const CISLitLocation &location, const char *name, const char *details, int type, int number, int distance, short direction);
    CLwtPoiResultEntry &operator=(const CLwtPoiResultEntry &other) __asm__("FUN_08f2b6b8");
    void set(const SLwtPosition &position, const CISLitLocation &location, const char *name, const char *details, int type, int number, int index, short language)
        __asm__("FUN_08f1fd34");
    void set(const SLwtPosition &position, const CISLitLocation &location, const char *name, int type, int number, int index, short language)
    {
        set(position, location, name, 0, type, number, index, language);
    }
    void setIndex(unsigned index) { m_index = index; }
    void setHasDetails(int hasDetails) { m_hasDetails = hasDetails; }
    void setType(int type, int number)
    {
        m_type = type;
        m_number = number;
    }
    void setType(int index, int type, int number)
    {
        m_index = index;
        m_type = type;
        m_number = number;
    }
    const char *getName() const { return m_name; }
    const int &getType() const { return m_type; }
    const unsigned &getIndex() const { return m_index; }
    const short &getLanguage() const { return m_language; }
    const int &getKind() const { return m_kind; }
    const int &getElementAmount() const { return m_elementAmount; }
    const CISLitLocation &getLocation() const { return m_location; }
    const char *getDetails() const __asm__("FUN_08f24fc8");
    void setDetails(const char *details) __asm__("FUN_08f1fe60");
    void setName(const char *name) __asm__("FUN_08f1fe90");
    int isAfter(const CLwtPoiResultEntry &other) const { return m_index > other.m_index; }
    void load(CISLitDatabaseIterator *iterator, int isNumbered) __asm__("FUN_08f1feac");

    SLwtPosition m_position;
    char m_name[NameSize];
    char m_details[DetailSize];
    unsigned m_index;
    short m_language;
    int m_type;
    int m_number;
    CISLitLocation m_location;
    int m_kind;
    int m_elementAmount;
    char m_text[128];
    int m_hasDetails;
    int m_detailCountry;
    CLwtPoiResultEntry *m_next;
    CLwtPoiResultEntry *m_previous;
    const CISLitDatabaseIterator *m_source;
    int m_isSelected;
};

class CLwtPoiResultList {
public:
    CLwtPoiResultList(CLwtPoiResultEntry *entries, CLwtPoiResultEntry **sorted, unsigned short capacity, unsigned short amount);
    ~CLwtPoiResultList();
    unsigned short allocate(unsigned amount) __asm__("FUN_08f2b820");
    void clear() __asm__("FUN_08f2b938");
    CLwtPoiResultEntry *getFree() __asm__("FUN_08f2b96c");
    CLwtPoiResultEntry *findPosition(unsigned index) const __asm__("FUN_08f2b9d4");
    void insert(CLwtPoiResultEntry *entry, CLwtPoiResultEntry *position) __asm__("FUN_08f2ba14");
    void remove(CLwtPoiResultEntry *entry) __asm__("FUN_08f2ba9c");
    CLwtPoiResultEntry *find(const CISLitLocation &location, int type, int number, const char *name) __asm__("FUN_08f2bb14");
    int add(const CLwtPoiResultEntry &entry, int isReplacing) __asm__("FUN_08f2bbd0");
    CLwtPoiResultEntry *findName(const char *name, int isSorted) const __asm__("FUN_08f2bf54");
    unsigned short finish(unsigned maximum, int isNumbered) __asm__("FUN_08f2bd44");
    void sort() __asm__("FUN_08f2be60");
    unsigned short load(int isNumbered) __asm__("FUN_08f2bec4");
    void keepSelected(unsigned maximum) __asm__("FUN_08f2bff8");
    void keepSelectedOnly(int isSorting) __asm__("FUN_08f2c11c");
    short findLast(const char *name, short position, int isSorted) __asm__("FUN_08f2c318");
    void setIterator(CISLitDatabaseIterator *iterator) __asm__("FUN_08f1c5d0");
    unsigned short getAmount() const __asm__("FUN_08f16fd8");
    CLwtPoiResultEntry *getEntries() const __asm__("FUN_08f16fb8");
    CLwtPoiResultEntry **getSortedEntries() const __asm__("FUN_08f16fc8");
    int isFull() const __asm__("FUN_08f1c5e0");
    unsigned getLastIndex() const __asm__("FUN_08f2c538");
    short select(const char *text, int mode) __asm__("FUN_08f2c37c");

    CLwtPoiResultEntry *m_entries;
    CLwtPoiResultEntry **m_sorted;
    unsigned short m_capacity;
    unsigned short m_amount;
    short m_finishedAmount;
    short m_openAmount;
    short m_changeAmount;
    CLwtPoiResultEntry *m_last;
    CLwtPoiResultEntry *m_head;
    CLwtPoiResultEntry *m_tail;
    CISLitDatabaseIterator *m_iterator;
    int m_isAllocated;
};

class CLwtPoiEntryIterator {
public:
    CLwtPoiEntryIterator(CLwtPoiResultEntry *entries, CLwtPoiResultEntry **sorted, int amount);
    ~CLwtPoiEntryIterator();
    void start(int position, int step, int isSorted) __asm__("FUN_08f25e70");
    CLwtPoiResultEntry *getNext() __asm__("FUN_08f25e88");
    short find(const char *name, int isSorted, int isExact) __asm__("FUN_08f25ecc");
    short findLast(const char *name, short position, int isSorted, int isExact) __asm__("FUN_08f2c278");

    CLwtPoiResultEntry *m_entries;
    CLwtPoiResultEntry **m_sorted;
    int m_amount;
    int m_position;
    char m_step;
    int m_isSorted;
};

class CLwtPoiResultHandle {
public:
    enum State { StateFailed = 0, StateSearching = 1, StateFinished = 2, StateCancelled = 3 };

    CLwtPoiResultHandle(State state);
    CLwtPoiResultHandle(CLwtPoiResultList *list, State state, int isMore, unsigned short amount);
    CLwtPoiResultList *getList() const __asm__("FUN_08f16fec");
    unsigned short getAmount() const __asm__("FUN_08f25038");
    int getRadius() const __asm__("FUN_08f25a8c");
    int getState() const __asm__("FUN_08f16ffc");

    CLwtPoiResultList *m_list;
    State m_state;
    int m_isMore;
    unsigned short m_amount;
};

class CLwtPoiResultCursor {
public:
    virtual ~CLwtPoiResultCursor();
    virtual CLwtPoiResultEntry *getNext() = 0;
    virtual CLwtPoiResultEntry *getPrevious() = 0;
    virtual void moveToFirst() = 0;
    virtual void moveToLast() = 0;
    virtual short getAmount() = 0;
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
