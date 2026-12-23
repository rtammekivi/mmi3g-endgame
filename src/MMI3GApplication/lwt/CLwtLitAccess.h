#ifndef CLWTLITACCESS_H
#define CLWTLITACCESS_H

#pragma interface

#include "CISLitSearchPool.h"

class CISGdbLitMainDirectory;
class CLwtNameTable;
class CLwtTextQuery;

class CLwtLitAccess {
public:
    enum Activity { Searching = 1, Opening = 2, ReadingCharacters = 4, ReadingResult = 8, Finding = 16, Locating = 64 };

    CLwtLitAccess();
    void open() __asm__("FUN_08f099ac");
    int isOpen(int isNameOptional) const __asm__("FUN_08f07110");
    void close() __asm__("FUN_08f09580");
    bool isUtf8() const __asm__("FUN_08f094f8");
    int goTo(CISLitColumns *columns, int mode) __asm__("FUN_08f096d4");
    int openResult(int index, CISLitColumns *columns, unsigned long long *types, int isChildOpen, int isComplete)
        __asm__("FUN_08f097d0");
    int getResult(int index, int isExact, const char *text, CISLitSearchMatch *match, int *isMore, void *context)
        __asm__("FUN_08f0982c");
    int goToPoiGeoIndex(const CISLitColumns *columns, int x, int y, CISLitPoiHandler *handler) __asm__("FUN_08f098ac");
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

    CISGdbLitMainDirectory *m_directory;
    CISLitSearchPool *m_pool;
    CISLitSearchPool *m_namePool;
    CISLitDatabaseIterator *m_iterator;
    CLwtTextQuery *m_textQuery;
    CISLitDecodeTree *m_tree;
    unsigned long long m_columnFlags;
    int m_lowestValue;
    int m_activity;
    char m_separator;
};

CLwtLitAccess *getLwtLitAccess() __asm__("FUN_08f0953c");

#endif
