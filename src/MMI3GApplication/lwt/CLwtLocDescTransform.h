#ifndef CLWTLOCDESCTRANSFORM_H
#define CLWTLOCDESCTRANSFORM_H

#pragma interface

#include "CLwtJobBase.h"

class CLwtLocDescTransform : public CLwtJobBase {
public:
    enum { ColumnCity = 3, ColumnRefinement = 5, ColumnStreet = 24, ColumnCrossing = 25, ColumnAmount = 34 };

    CLwtLocDescTransform() __asm__("FUN_08f071d0");
    virtual ~CLwtLocDescTransform();
    virtual int openDatabase() __asm__("FUN_08f0ec30");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f0fdd0");

    int cutAmbiguity(CISLitColumns *columns, int column) __asm__("FUN_08f0ee1c");
    void replaceAlias(CISLitColumns *columns) __asm__("FUN_08f0ee68");
    int isSameName(const char *name, const char *text) __asm__("FUN_08f0ef80");
    int alterStreet(CISLitColumns *columns) __asm__("FUN_08f0efb0");
    int alterCity(CISLitColumns *columns, int isStreetUsed) __asm__("FUN_08f0f214");
    int getMatchState(CISLitColumns *columns, int isStreet) __asm__("FUN_08f0f5b4");
    int alterCrossing(CISLitColumns *columns) __asm__("FUN_08f0f63c");
    int alterCityRefinement(CISLitColumns *columns) __asm__("FUN_08f0f9b4");

private:
    int m_isUtf8;
};

#endif
