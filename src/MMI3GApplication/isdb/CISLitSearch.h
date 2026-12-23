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
    enum { TextSize = 120, ChildAmount = 8, KindRoot = 1, KindRange = 2, TypeRoot = 1, TypeCrossing = 9, TypeStreet = 10, TypeName = 16, TypePoi = 19, TypeLocation = 99 };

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
    unsigned short m_resultAmount;
    int m_amount;
    int m_position;
    int m_total;
    CISLitArea m_area;
    short m_childAmount;
    short m_children[ChildAmount];
};

class CISLitPoiHandler;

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
    int open(int *index, int mode) __asm__("FUN_08cd17b8");
    int addLocation() __asm__("FUN_08cd258c");
    int addLocations(int isSingle) __asm__("FUN_08cd26ac");
    void copyChildren(int index) __asm__("FUN_08cd2644");
    int addDetails() __asm__("FUN_08cd2118");
    int restoreAddress(int isKept) __asm__("FUN_08cd9434");
    int enterTarget(int isKept) __asm__("FUN_08cd9988");
    int enterParentTarget(int index, int isKept) __asm__("FUN_08cda408");
    int enter(int index) __asm__("FUN_08cd72e0");
    void openNext() __asm__("FUN_08cd277c");
    int findChild(int index, int type) const __asm__("FUN_08cd27a4");
    const char *getText(const CISLitLocation *location) __asm__("FUN_08cd2ba4");
    const char *getRecordText(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd2bd4");
    int selectValue(int type, int value) __asm__("FUN_08cd2c28");
    int selectText(int type, const char *text) __asm__("FUN_08cd2c78");
    const char *getTexts(CISLitDatabaseIterator *iterator, unsigned size, char *text) __asm__("FUN_08cd31ac");
    int findAncestorChild(int index) const __asm__("FUN_08cd3200");
    int readTarget() __asm__("FUN_08cd3334");
    int addTargetDetails(int isDetailed) __asm__("FUN_08cd2814");
    int openTarget(CISLitLocation location) __asm__("FUN_08cd3620");
    int isStreetSearch() const __asm__("FUN_08cd3a90");
    int getNextCharacters(short *characters, int maximum, int isComplete) __asm__("FUN_08cd4800");
    int getNumberCharacters(int hasSides, int maximum, short *characters) __asm__("FUN_08cd3abc");
    int getTextCharacters(short *characters, int maximum, int isComplete) __asm__("FUN_08cd3d10");
    int countMatches(const char *text, int size) __asm__("FUN_08cd4178");
    int isAccepted(CISLitIterator *iterator) __asm__("FUN_08cd439c");
    int isRootOpen() const __asm__("FUN_08cd4fb8");
    int hasNext() const __asm__("FUN_08cd4fe6");
    const CISLitSearchEntry *getEntry(int index) const __asm__("FUN_08cd2610");
    int getType() const __asm__("FUN_08ccb4c0");
    int isNumberOpen() const __asm__("FUN_08ccb4d8");
    int isDirectory() const __asm__("FUN_08cd501e");
    unsigned getSides() __asm__("FUN_08cd524c");
    int openName(int isFirst, int mode) __asm__("FUN_08cda624");
    int hasNames(const CISLitLocation *location) __asm__("FUN_08cdade0");
    const char *readText(int index, CISLitLocation *first, CISLitLocation *last, int mode, char *prefix, char *suffix) __asm__("FUN_08cd5d10");
    int readNumber(int index, int *number, CISLitLocation *location) __asm__("FUN_08cd3f5c");
    int getState(const CISLitLocation *location) const __asm__("FUN_08cd5048");
    const char *getName() __asm__("FUN_08ccb508");
    int positionCurrent(const CISLitLocation *location) __asm__("FUN_08cd1b84");
    void loadTree(const CISLitLocation &location, int amount) __asm__("FUN_08cd1d74");
    int setValue(int value) __asm__("FUN_08cd1eac");
    void collectRanges() __asm__("FUN_08cd3648");
    int collectTexts(const CISLitSearchEntry &entry) __asm__("FUN_08cd3750");
    void setNumber(const char *text, CISLitSearchEntry *entry) __asm__("FUN_08cd40e0");
    int getRangeTexts(char *text, int size) __asm__("FUN_08cd50e0");
    CISLitLocation getSideLocation(int side) __asm__("FUN_08cd51b0");
    int openEntry(int index, int isNew) __asm__("FUN_08cd8f78");
    int search(int value, int isKept) __asm__("FUN_08cd7490");
    int searchText(const char *text, int size, int mode, int isExact) __asm__("FUN_08cd5360");
    int enterValue(int type, int value) __asm__("FUN_08cd92d4");
    int enterText(int type, const char *text) __asm__("FUN_08cd9360");
    void restart(int value) __asm__("FUN_08cda414");
    int enterLinkedName(const char *text) __asm__("FUN_08cd9664");
    void setStreet(int isStreet) __asm__("FUN_08ccb4f8");
    void setNextIndex(int index) __asm__("FUN_08ccb500");
    int enterStreet() __asm__("FUN_08cda48c");
    int readNames(const CISLitLocation *location, char *street, char *suffix, CISLitLocation &first, CISLitLocation *last, char *city) __asm__("FUN_08cd2e80");
    const char *getFirstText(int *state, int mode, char *prefix, CISLitLocation *last, CISLitLocation *first, char *suffix) __asm__("FUN_08cd68a0");
    const char *getNextText(int *state, int mode, char *prefix, CISLitLocation *last, CISLitLocation *first, char *suffix) __asm__("FUN_08cd65fc");
    int countTexts(int total, int amount, int &position, int &matches, int &texts) __asm__("FUN_08cd697c");
    int countNumbers() __asm__("FUN_08cd52bc");
    int addTargets() __asm__("FUN_08cd23a4");
    int findCrossing(const CISLitLocation *location, int isDistrict, int index, char *text) __asm__("FUN_08cd2ce8");
    int readCharacter(const unsigned char **text, int *size) const __asm__("FUN_08cd4090");
    int searchRemaining(const char *text, int size) __asm__("FUN_08cd408c");
    int openLocation(unsigned index) __asm__("FUN_08cd38c0");
    int nextRange(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd4400");
    const char *getIteratorText(CISLitDatabaseIterator *iterator) __asm__("FUN_08cd31a0");
    int nextText(int mode) __asm__("FUN_08cd6ac8");
    int searchName(int x, int y, const char *text, CISLitPoiHandler *handler) __asm__("FUN_08cdae88");
    int isCancelled() const __asm__("FUN_08cd15a8");

    const CISLitSearchEntry &getCurrent() const { return m_entries[m_current]; }
    int getCurrentIndex() const { return m_current; }
    CISLitSearchEntry &getCurrent() { return m_entries[m_current]; }
    static int isUnset(CISLitLocation location) { return location.m_block < 0; }
    int getTreeEncoding() const { return m_treeEncoding; }
    int getTreeSize() const { return m_treeSize; }
    int isTreeWanted() const { return m_hasTree; }
    const CISLitLocationList *getList() const { return (const CISLitLocationList *)&m_list; }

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
    union {
        unsigned m_flags;
        struct {
            unsigned m_reservedFlags : 28;
            unsigned m_treeEncoding : 1;
            unsigned m_hasTree : 1;
            unsigned m_treeSize : 1;
            unsigned m_unusedFlag : 1;
        };
    };
    int m_result;
    CISLitLocation m_nextLocation;
    int m_nextIndex;
    char m_hasNext;
    int m_nextValue;
    CISLitDecodeTree *m_tree;
    char m_resultText[120];
    CISLitIndexBuffer m_indexBuffer;
    CISLitBuffer m_buffer;
    int m_isStreet;
    int m_rangeAmount;
};

#endif
