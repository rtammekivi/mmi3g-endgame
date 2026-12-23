#ifndef CLWTCOUNTRYDETAILS_H
#define CLWTCOUNTRYDETAILS_H

#pragma interface

#include "CLwtJobBase.h"

struct SLwtCountryResult;

class CLwtCountryDetails : public CLwtJobBase {
public:
    enum { FieldSize = 16, TextSize = 120, PageSize = 10 };
    enum { ColumnSet = 0, ColumnCountry = 1 };

    CLwtCountryDetails();
    virtual ~CLwtCountryDetails();
    virtual int openDatabase() __asm__("FUN_08f14f34");
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f15d74");

    void reset() __asm__("FUN_08f14f88");
    void fillResult(SLwtCountryResult *result) __asm__("FUN_08f14fc4");
    int splitFields(const char *text, char separator) __asm__("FUN_08f1519c");
    int findItemByName(const char *name, int column) __asm__("FUN_08f1525c");
    void findCountrySet(short number) __asm__("FUN_08f153b4");
    int translateItemByAbbreviation(int column, short number) __asm__("FUN_08f15714");
    int isAbbreviation(const char *abbreviation, int kind, const char *text) __asm__("FUN_08f158f4");
    int findSetByAbbreviation(const char *abbreviation, int kind, short number) __asm__("FUN_08f15998");
    int findInColumns(const CISLitColumns *columns, const char *abbreviation, int kind) __asm__("FUN_08f15ad0");
    int findByAbbreviation(const char *abbreviation, int kind, short number) __asm__("FUN_08f15c28");
    int findCountryName(const char *name, char *country, int size, short number) __asm__("FUN_08f1605c");

private:
    CISLitLocation m_location;
    char m_abbreviation[FieldSize];
    char m_secondCode[FieldSize];
    char m_firstCode[FieldSize];
    char m_dialCode[FieldSize];
    char m_set[TextSize];
    char m_name[TextSize];
    int m_hasSets;
};

#endif
