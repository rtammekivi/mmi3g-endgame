#ifndef CLWTPOICATEGORIESPELLER_H
#define CLWTPOICATEGORIESPELLER_H

#pragma interface

#include "CLwtSpellChars.h"
#include "CLwtTextQuery.h"

struct CLwtPoiCategorie {
    enum { TextSize = 120, FlagSubcategories = 1 };

    const char *getName() const __asm__("FUN_08f1aa40");

    char m_name[TextSize];
    int m_number;
    unsigned short m_flags;
    int m_x;
    int m_y;
    CISLitLocation m_location;
};

class CLwtPoiCategorieIterator {
public:
    CLwtPoiCategorieIterator(CLwtPoiCategorie *categories, CLwtPoiCategorie **sorted, int amount);
    ~CLwtPoiCategorieIterator();

    void setPosition(int index, char step, int isSorted) __asm__("FUN_08f1b372");
    CLwtPoiCategorie *getNext() __asm__("FUN_08f1b38a");
    short find(const char *name, int isSorted, int isExact) __asm__("FUN_08f1b474");

private:
    CLwtPoiCategorie *m_categories;
    CLwtPoiCategorie **m_sorted;
    int m_amount;
    int m_index;
    char m_step;
    int m_isSorted;
};

class CLwtPoiCategorieSpeller {
public:
    enum { ColumnAmount = 23, NoColumn = -1, TypeCategory = 22, TypeName = 15, DefaultCapacity = 64 };
    enum { FirstColumn = 7, LastColumn = 17, FirstCustomNumber = 600, LastCustomNumber = 799 };
    enum { TextOffset = 16, NextTextOffset = 136 };

    CLwtPoiCategorieSpeller(CNavDataQueue *queue);
    ~CLwtPoiCategorieSpeller();

    CLwtPoiCategorie *getCategories() const __asm__("FUN_08f1aa84");
    CLwtPoiCategorie **getSortedCategories() const __asm__("FUN_08f1aa70");
    void readLocations() __asm__("FUN_08f1ac7c");
    int allocate(unsigned short amount) __asm__("FUN_08f1ad70");
    int isSameSearch(const CISLitColumns *columns) __asm__("FUN_08f1ae5c");
    int buildList(CISLitColumns *columns, int isComplete) __asm__("FUN_08f1aeb4");
    static int compare(const void *first, const void *second) __asm__("FUN_08f1b2ec");
    short findLast(const char *name, short first, int isSorted) __asm__("FUN_08f1b3cc");
    short findFirst(const char *name, int isSorted) __asm__("FUN_08f1b52c");
    short getCategoryColumn(const CISLitColumns *columns) __asm__("FUN_08f1b64c");
    int prepareSearch(const CISLitColumns *columns) __asm__("FUN_08f1b6e8");
    void *getCount(void *request) __asm__("FUN_08f1b770");
    CLwtPoiCategorie **getList(CISLitColumns *columns, unsigned short *amount, int isComplete) __asm__("FUN_08f1b83c");
    int writeList(void *message) __asm__("FUN_08f1bb58");
    int spell(void *message) __asm__("FUN_08f1bd88");

private:
    CNavDataQueue *m_queue;
    CLwtColumns m_columns;
    int m_column;
    int m_hasLocations;
    char *m_buffer;
    CLwtPoiCategorie *m_categories;
    CLwtPoiCategorie **m_sorted;
    unsigned short m_capacity;
    unsigned short m_amount;
    short m_categoryColumn;
    int m_kind;
    int m_isComplete;
    const char *m_name;
};

#endif
