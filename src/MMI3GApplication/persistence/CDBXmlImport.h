#ifndef CDBXMLIMPORT_H
#define CDBXMLIMPORT_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CSPHPersistenceClientBase.h"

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
    XMLNode getChildNode(const char *name, int *i = 0) const __asm__("FUN_0907f344");
    XMLNode getChildNode(const char *name, int j) const __asm__("FUN_0907f3ec");
    int nChildNode(const char *name) const __asm__("FUN_0907f2f4");
    const char *getAttribute(const char *name, int *i = 0) const __asm__("FUN_0907f284");
    const char *getText(int i = 0) const __asm__("FUN_0907f470");

private:
    void *d;
};

class XMLParserBase64Tool {
public:
    XMLParserBase64Tool();
    ~XMLParserBase64Tool();
    unsigned char *decode(const char *inString, int *outByteLen = 0, int *xe = 0) __asm__("FUN_0907f754");

private:
    void *buf;
    int buflen;
};

class CDatabaseWriter {
public:
    int writeInt(const int &nameSpace, const long long &key, const int &value) __asm__("FUN_088ffd40");
    int writeString(const int &nameSpace, const long long &key, const CHBString &text) __asm__("FUN_089001c0");
    int writeBuffer(const int &nameSpace, const long long &key, const CSPHPersistenceData &data)
        __asm__("FUN_08901408");
};

class CDBXmlImport {
public:
    void parseXmlAndUpdateDB(const char *file) __asm__("FUN_089026dc");

private:
    enum { INTEGER_TABLE, STRING_TABLE, BUFFER_TABLE };

    bool parseTable(int type, const CHBString &table, const CHBString &entry, const XMLNode &root)
        __asm__("FUN_089021d4");
    CHBString tableName(int type) __asm__("FUN_089020a8");

    CDatabaseWriter *m_database;
};

#endif
