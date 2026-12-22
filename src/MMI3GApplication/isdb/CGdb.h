#ifndef CGDB_H
#define CGDB_H

#include "CHeapManagement.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"
#include "CGdbLoader.h"

#pragma interface

class CGdbBlobDirectory;
class CGdbLevel;
class CGdbPointer;
class CGdbRefTableMainDirectory;

class CGdbReleasePointer {
public:
    ~CGdbReleasePointer();

    void clear() __asm__("FUN_08cc4954");

private:
    CHeapObject *m_object;
};

class CGdb : public CHeapObject {
public:
    enum { MaximumLevelAmount = 32 };

    CGdb(CHeapManagement *management);
    virtual ~CGdb();

    static bool create(CHeapManagement *management, CGdbPointer &gdb) __asm__("FUN_08cb117c");
    void close() __asm__("FUN_08cb1228");
    void processInacessible() __asm__("FUN_08cb1430");
    bool read(int offset, char *data, int size) __asm__("FUN_08cb1600");

    CGdbLoader *getLoader() const { return m_loader; }
    int isExternal() const { return m_flags >> 4 & 1; }
    int hasLoader() const { return m_loader != 0; }
    CHeapManagement *getManagement() const { return m_management; }

    int m_formatVersion;
    int m_header[213];
    int m_isOpen;
    int m_888;
    int m_892[3];
    int m_904;
    char m_name[16];
    char m_description[260];
    int m_databaseId;
    short m_levelAmount;
    CGdbLevel *m_levels[MaximumLevelAmount];
    int m_1320;
    char m_1324[252];
    int m_1576;
    short m_1580;
    short m_1582;
    int m_1584;
    int m_1588;
    short m_1592;
    short m_1594;
    int m_flags;
    CGdbLoader *m_loader;
    CGdbRefTableMainDirectory *m_refTableDirectory;
    int m_1608;
    CGdbBlobDirectory *m_blobDirectory;
    CGdbReleasePointer m_1616;
    int m_1620;
    short m_1624;
    CHeapManagement *m_management;
};

class CGdbPointer : public CHeapObjectPointer {
};

#endif
