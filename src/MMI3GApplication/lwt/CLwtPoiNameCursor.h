#ifndef CLWTPOINAMECURSOR_H
#define CLWTPOINAMECURSOR_H

#pragma interface

#include "CLwtPoiCategorieList.h"
#include "CLwtPoiSearchResult.h"

class CLwtPoiNameCursor : public CLwtPoiCategorieCursor {
public:
    enum { NoEntry = -1 };

    CLwtPoiNameCursor(CLwtPoiResultList *list);
    virtual ~CLwtPoiNameCursor();
    virtual CLwtPoiCategorie *getNext() __asm__("FUN_08f25920");
    virtual CLwtPoiCategorie *getPrevious() __asm__("FUN_08f25964");
    virtual void moveToFirst() __asm__("FUN_08f259a4");
    virtual void moveToLast() __asm__("FUN_08f259bc");
    virtual int getAmount() __asm__("FUN_08f259d4");

    int open(const char *text) __asm__("FUN_08f25710");

private:
    CLwtPoiResultList *m_list;
    short m_first;
    short m_last;
    short m_index;
};

#endif
