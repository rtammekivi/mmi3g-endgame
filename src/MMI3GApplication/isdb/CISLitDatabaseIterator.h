#ifndef CISLITDATABASEITERATOR_H
#define CISLITDATABASEITERATOR_H

#pragma interface

#include "CISLitIterator.h"

struct CISLitBlockInfo {
    const char *m_data;
    int m_type;
    void *m_tree;
};

class CISLitBlockSource {
public:
    virtual CISLitBlockInfo *getInfo() = 0;
};

class CISLitDatabase {
public:
    virtual void *loadBlock(int block, int *size, const char **data, const CISLitCursor **cursor) = 0;
    virtual void releaseBlock(void *block) = 0;
    virtual int isCancelled() = 0;
    virtual CISLitBlockInfo *getInfo() = 0;
};

class CISLitDatabaseIterator : public CISLitIterator {
public:
    enum { CopiedSize = 2503 };

    CISLitDatabaseIterator(CISLitDatabase *database);
    ~CISLitDatabaseIterator();

    CISLitDatabaseIterator &operator=(const CISLitDatabaseIterator &other) __asm__("FUN_08ccead0");
    void reset() __asm__("FUN_08cceaa4");
    void setBlock(void *block) __asm__("FUN_08ccea0c");
    void close() __asm__("FUN_0822c41c");
    CISLitLocation getLocation() const __asm__("FUN_08ccea6c");
    const CISLitArea *getTileArea() const __asm__("FUN_0822c408");
    int seek(int block, int index, const CISLitLocationList *list, int mode) __asm__("FUN_08cceb48");
    int position(const CISLitLocation *location, const CISLitLocationList *list, int mode) __asm__("FUN_0822c434");
    int next() __asm__("FUN_08ccece8");
    int previous() __asm__("FUN_08cced30");
    const char *getDisplayText() __asm__("FUN_0822c3dc");
    int getElementAmount() __asm__("FUN_08cd2b64");

    CISLitDatabase *m_database;
    void *m_loadedBlock;
    int m_blockIndex;
    const CISLitCursor *m_cursors;
};

#endif
