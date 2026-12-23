#ifndef CLWTLITACCESS_H
#define CLWTLITACCESS_H

#pragma interface

#include "CISLitSearchPool.h"

class CLwtNameTable;

class CLwtLitAccess {
public:
    int search(CISLitColumns *columns, int mode) __asm__("FUN_08f09684");
    int getNextCharacters(CISLitColumns *columns, char *statistics, unsigned short *characters, int amount, int isUnique) __asm__("FUN_08f09798");
    int find(int first, int last, int isExact, const char *text, void *results, int *isMore, void *query, void *context) __asm__("FUN_08f09868");
    int getText(int index, int first, int second, void *result, void *query, void *context) __asm__("FUN_08f0982c");
    int getCharacters(void *context, CISLitColumns *columns, void *statistics, int mode, int isUnique) __asm__("FUN_08f097d0");
    CISLitSearchPool *getPool() __asm__("FUN_08f070f0");
    CISLitDatabaseIterator *getIterator() __asm__("FUN_08f07100");
    CISLitSearchPool *getNamePool() const __asm__("FUN_08f1e720");
    void *getSource() __asm__("FUN_08f09668");
    int openLocation(const CISLitLocation *location, CISLitColumns *columns) __asm__("FUN_08f09904");
    int position(const CISLitLocation *location, const CISLitLocationList *list, int mode) __asm__("FUN_08f09958");

    CISLitDecodeTree *getTree() const __asm__("FUN_08f1aac0");

    CLwtNameTable *getNameTable() const __asm__("FUN_08f1e730");
    char getSeparator() __asm__("FUN_08f07156");
    unsigned long long getColumnFlags() __asm__("FUN_08f07144");

    CISLitDatabase *m_database;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
};

CLwtLitAccess *getLwtLitAccess() __asm__("FUN_08f0953c");

#endif
