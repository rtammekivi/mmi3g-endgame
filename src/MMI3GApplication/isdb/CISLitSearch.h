#ifndef CISLITSEARCH_H
#define CISLITSEARCH_H

#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CISLitDecodeTree.h"

struct CISLitSearchList {
    CISLitSearchList();

    int m_type;
    short m_amount;
    short m_indices[81];
};

class CISLitSearchEntry {
public:
    enum { TextSize = 120, ChildAmount = 8, KindRoot = 1, TypeLocation = 99, TypeStreet = 10, TypeName = 16 };

    CISLitSearchEntry();
    void reset() __asm__("FUN_08cd14a0");

    short m_parent;
    short m_origin;
    short m_link;
    char m_isHidden;
    int m_type;
    int m_kind;
    char m_text[TextSize];
    int m_value;
    CISLitLocation m_location;
    CISLitLocation m_first;
    CISLitLocation m_last;
    CISLitLocation m_target;
    CISLitLocation m_previous;
    int m_firstValue;
    int m_lastValue;
    int m_state;
    int m_filter;
    int m_isFinished;
    int m_isRestricted;
    int m_reserved;
    int m_amount;
    int m_position;
    int m_total;
    CISLitArea m_area;
    short m_childAmount;
    short m_children[ChildAmount];
};

class CISLitSearch {
public:
    enum { EntryAmount = 40 };

    CISLitSearch(CISLitDatabase *database);
    ~CISLitSearch();

    int findParent(int index, int type) const __asm__("FUN_08cd1aa0");
    void setCurrent(int index) __asm__("FUN_08cd1ac6");
    CISLitDatabaseIterator *getNextRange(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd1cd4");
    CISLitDatabaseIterator *getFirstRange(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd324c");
    CISLitSearchEntry *addEntry(int parent, const CISLitLocation &location, int type, int kind) __asm__("FUN_08cd1f94");
    int positionTarget(const CISLitLocation *location) __asm__("FUN_08cd2044");
    void open(const int *index, int mode) __asm__("FUN_08cd17b8");
    int addLocation() __asm__("FUN_08cd258c");
    int addLocations(int isSingle) __asm__("FUN_08cd26ac");
    void copyChildren(int index) __asm__("FUN_08cd2644");
    void openNext() __asm__("FUN_08cd277c");
    int findChild(int index, int type) const __asm__("FUN_08cd27a4");
    const char *getText(const CISLitLocation *location) __asm__("FUN_08cd2ba4");
    const char *getRecordText(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd2bd4");
    int selectValue(int type, int value) __asm__("FUN_08cd2c28");
    int selectText(int type, const char *text) __asm__("FUN_08cd2c78");
    const char *getTexts(CISLitDatabaseIterator *iterator, unsigned size, char *text) __asm__("FUN_08cd31ac");
    int findAncestorChild(int index) const __asm__("FUN_08cd3200");
    int readTarget() __asm__("FUN_08cd3334");
    int openTarget(CISLitLocation location) __asm__("FUN_08cd3620");
    int isStreetSearch() const __asm__("FUN_08cd3a90");
    int isAccepted(CISLitIterator *iterator) __asm__("FUN_08cd439c");
    int isRootOpen() const __asm__("FUN_08cd4fb8");
    int hasNext() const __asm__("FUN_08cd4fe6");
    int isDirectory() const __asm__("FUN_08cd501e");
    unsigned getSides() __asm__("FUN_08cd524c");
    int openName(int isFirst, int mode) __asm__("FUN_08cda624");
    int hasNames(const CISLitLocation *location) __asm__("FUN_08cdade0");
    const char *readText(int index, CISLitLocation *first, CISLitLocation *last, int mode, char *prefix, char *suffix) __asm__("FUN_08cd5d10");
    int readNumber(int index, void *number, char *text) __asm__("FUN_08cd3f5c");
    int getState(const void *location) const __asm__("FUN_08cd5048");
    const char *getName() __asm__("FUN_08ccb508");

    const CISLitSearchEntry &getCurrent() const { return m_entries[m_current]; }

    CISLitDatabase *m_database;
    CISLitDatabaseIterator m_iterator;
    CISLitDatabaseIterator m_rangeIterator;
    CISLitDatabaseIterator m_targetIterator;
    CISLitDatabaseIterator m_textIterator;
    CISLitSearchList m_list;
    CISLitSearchEntry m_entries[EntryAmount];
    int m_current;
    int m_amount;
    int m_number;
    char m_suffix[4];
    int m_mode;
    short m_isFirst;
    short m_level;
    int m_position;
    int m_firstIndex;
    int m_lastIndex;
    int m_textIndex;
    int m_block;
    CISLitLocation m_location;
    int m_locationIndex;
    unsigned m_flags;
    int m_result;
    CISLitLocation m_nextLocation;
    int m_nextIndex;
    char m_hasNext;
    int m_nextValue;
    CISLitTreeNode *m_tree;
    int m_treeIndex;
    int m_treeAmount;
    int m_treeTotal;
    char m_resultText[108];
    CISLitIndexBuffer m_indexBuffer;
    CISLitBuffer m_buffer;
    int m_isStreet;
    int m_rangeAmount;
};

#endif
