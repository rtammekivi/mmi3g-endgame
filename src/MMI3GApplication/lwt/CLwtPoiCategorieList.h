#ifndef CLWTPOICATEGORIELIST_H
#define CLWTPOICATEGORIELIST_H

#pragma interface

#include "CISLitDatabaseIterator.h"
#include "CLwtListReply.h"
#include "CLwtPoiCategorieSpeller.h"

class CLwtPoiCategorieCursor {
public:
    CLwtPoiCategorieCursor();
    virtual ~CLwtPoiCategorieCursor();
    virtual CLwtPoiCategorie *getNext() = 0;
    virtual CLwtPoiCategorie *getPrevious() = 0;
    virtual void moveToFirst() = 0;
    virtual void moveToLast() = 0;
    virtual int getAmount() = 0;
};

class CLwtPoiCategorieListCursor : public CLwtPoiCategorieCursor {
public:
    CLwtPoiCategorieListCursor(CLwtPoiCategorieSpeller *speller);
    virtual ~CLwtPoiCategorieListCursor();
    virtual CLwtPoiCategorie *getNext() __asm__("FUN_08f1c078");
    virtual CLwtPoiCategorie *getPrevious() __asm__("FUN_08f1c0d8");
    virtual void moveToFirst() __asm__("FUN_08f1c138");
    virtual void moveToLast() __asm__("FUN_08f1c150");
    virtual int getAmount() __asm__("FUN_08f1c16a");

    int open(const char *text, short end, int isSorted) __asm__("FUN_08f1b600");

private:
    CLwtPoiCategorieSpeller *m_speller;
    short m_end;
    short m_index;
    short m_first;
    int m_isSorted;
};

class CLwtPoiCategorieSpellCursor : public CLwtPoiCategorieCursor {
public:
    CLwtPoiCategorieSpellCursor(CLwtPoiCategorieSpeller *speller);
    virtual ~CLwtPoiCategorieSpellCursor();
    virtual CLwtPoiCategorie *getNext() __asm__("FUN_08f1bf8c");
    virtual CLwtPoiCategorie *getPrevious() __asm__("FUN_08f1bfd8");
    virtual void moveToFirst() __asm__("FUN_08f1c020");
    virtual void moveToLast() __asm__("FUN_08f1c038");
    virtual int getAmount() __asm__("FUN_08f1c050");

    int open(const char *text) __asm__("FUN_08f1b594");

private:
    CLwtPoiCategorieSpeller *m_speller;
    short m_first;
    short m_last;
    short m_index;
};

class CLwtPoiCategorieWriter {
public:
    CLwtPoiCategorieWriter(CLwtListReply *reply, unsigned short maximum, const char *text);

    static void setOptions(int hasLocations, int isLocated) __asm__("FUN_08f1aa50");
    static int addEntry(CLwtListReply *reply, const CLwtPoiCategorie *categorie) __asm__("FUN_08f1ab20");
    int getHasNext() const __asm__("FUN_08f1ad50");
    int getHasPrevious() const __asm__("FUN_08f1ad60");
    CLwtPoiCategorie *findPrevious(CLwtPoiCategorieCursor *cursor, int length) __asm__("FUN_08f1b978");
    CLwtPoiCategorie *findNext(CLwtPoiCategorieCursor *cursor, int length) __asm__("FUN_08f1b9d8");
    unsigned short writeList(CLwtPoiCategorieCursor *cursor, int isBackward) __asm__("FUN_08f1ba38");

private:
    CLwtListReply *m_reply;
    unsigned short m_maximum;
    const char *m_text;
    int m_hasNext;
    int m_hasPrevious;
};

#endif
