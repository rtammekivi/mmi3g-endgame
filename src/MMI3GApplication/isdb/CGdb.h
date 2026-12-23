#ifndef CGDB_H
#define CGDB_H

#include "CHeapManagement.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"
#include "CGdbCluster.h"
#include "CGdbLoader.h"
#include "CGdbRefTable.h"

#pragma interface

class CBlockIterator;
class CGdbBlobDirectory;
class CGdbLevel;
class CGdbLineRefCache;
class CGdbPointer;
class CGdbRefTableMainDirectory;

struct TGdbRefFinderLine;

struct TGdbPosition {
    int m_x;
    int m_y;
};

class CGdb : public CHeapObject {
public:
    enum { MaximumLevelAmount = 32 };

    CGdb(CHeapManagement *management);
    virtual ~CGdb();
    virtual void getDescription(char *description) __asm__("FUN_08cb3a5c");

    static bool create(CHeapManagement *management, CGdbPointer &gdb) __asm__("FUN_08cb117c");
    void close() __asm__("FUN_08cb1228");
    void processInacessible() __asm__("FUN_08cb1430");
    int openFile(CGdbLoader *loader, unsigned long long dataSize) __asm__("FUN_08cb27dc");
    bool read(unsigned offset, char *data, int size) __asm__("FUN_08cb1600");
    int readHeader() __asm__("FUN_08cb20f0");
    int readPrelude(int *version, unsigned *databaseId, unsigned short *headerOffset, unsigned short *headerSize)
        __asm__("FUN_08cb16a8");
    int readLevelHeader(int level, int offset, int size) __asm__("FUN_08cb181c");
    int readReferenceIndex(int refTableAmount, int offset, int size) __asm__("FUN_08cb1eb8");
    int readBlobTable(int blobAmount, int offset, int externalOffset, int size) __asm__("FUN_08cb1fd8");
    CGdbLevel *getLevel(int level) __asm__("FUN_08cb2920");
    int getLevelForScale(unsigned scale) __asm__("FUN_08cb2958");
    int readNextAttribute(CBlockIterator &iterator, const char *&name, const char *&data, unsigned short &size)
        __asm__("FUN_08cb313c");
    int readFirstAttribute(CBlockIterator &iterator, const char *&name, const char *&data, unsigned short &size)
        __asm__("FUN_08cb31b8");
    int findAttribute(const char *name, const char *&data, unsigned short &size) __asm__("FUN_08cb3228");
    CGdbRefTablePointer getRefTable(int blockIndex, int loadAndWait, int *outLayer234) __asm__("FUN_08cb32ac");
    CGdbTilePointer getTileForId(int id, int loadAndWait, int isRelative) __asm__("FUN_08cb2fc4");
    CGdbClusterPointer getClusterForTileId(int id, int loadAndWait) __asm__("FUN_08cb2a40");
    CGdbTilePointer getTileAtPosition(int level, int x, int y, int loadAndWait) __asm__("FUN_08cb2bf4");
    int matchPosition(const TGdbRefFinderLine &line, short level, int &x, int &y, short &direction, char *name,
                      int loadAndWait, CGdbLineRefCache *cache, TGdbPosition *precise) __asm__("FUN_08cb337c");
    int getTileIdAtPosition(int level, int x, int y, int loadAndWait, int *bounds) __asm__("FUN_08cb2dbc");

    unsigned getRefCounterUnsafe() const { return *(const short *)&m_references; }
    CGdbLoader *getLoader() const { return m_loader; }
    int isExternal() const { return m_flags >> 4 & 1; }
    int hasLongNames() const { return (unsigned)m_flags >> 1 & 1; }
    int hasLoader() const { return m_loader != 0; }
    unsigned short getLevelAmount() const { return m_levelAmount; }
    CHeapManagement *getManagement() const { return m_management; }

    int m_levelZeroClusters;
    int m_header[213];
    int m_isOpen;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_904;
    char m_name[16];
    char m_description[260];
    int m_databaseId;
    short m_levelAmount;
    CGdbLevel *m_levels[MaximumLevelAmount];
    int m_externalClusters[64];
    int m_externalClusterAmount;
    unsigned short m_headerOffset;
    unsigned short m_headerSize;
    int m_1584;
    int m_1588;
    short m_1592;
    short m_1594;
    int m_flags;
    CGdbLoader *m_loader;
    CGdbRefTableMainDirectory *m_refTableDirectory;
    int m_1608;
    CGdbBlobDirectory *m_blobDirectory;
    CHeapObjectPointer m_attributes;
    unsigned m_attributesSize;
    unsigned short m_attributeAmount;
    CHeapManagement *m_management;
};

class CGdbPointer : public CHeapObjectPointer {
public:
    CGdb *operator->() const { return (CGdb *)m_object; }
};

#endif
