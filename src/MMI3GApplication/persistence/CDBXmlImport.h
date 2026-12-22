#ifndef CDBXMLIMPORT_H
#define CDBXMLIMPORT_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct XMLResults {
    int error;
    int nLine;
    int nColumn;
};

class XMLNode {
public:
    static XMLNode parseFile(const char *filename, const char *tag, XMLResults *pResults) __asm__("FUN_0907f0cc");
    static const char *getError(int error) __asm__("FUN_0907d6d4");
    ~XMLNode();

private:
    void *d;
};

class CDBXmlImport {
public:
    void parseXmlAndUpdateDB(const char *file) __asm__("FUN_089026dc");

private:
    enum { INTEGER_TABLE, STRING_TABLE, BUFFER_TABLE };

    bool parseTable(int type, const CHBString &table, const CHBString &entry, const XMLNode &root)
        __asm__("FUN_089021d4");
};

#endif
