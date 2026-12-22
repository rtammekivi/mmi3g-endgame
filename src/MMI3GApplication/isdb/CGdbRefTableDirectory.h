#ifndef CGDBREFTABLEDIRECTORY_H
#define CGDBREFTABLEDIRECTORY_H

#include "CGdbRefTable.h"

#pragma interface

class CGdb;

class CGdbRefTableDirectory : public CHeapObject, public CHeapObjectLoader {
public:
    CGdbRefTableDirectory(CHeapObjectBasePointer *pointer, int tableAmount, int firstTable, const char *initFrom, CGdb *gdb);
    virtual ~CGdbRefTableDirectory();
    virtual void onLoaded(CHeapJobBase *job) __asm__("FUN_08cb54d8");
    virtual void getDescription(char *description) __asm__("FUN_08cb59fc");
    virtual void move(CHeapObject *target) __asm__("FUN_08cb5984");
    virtual int load(CHeapObjectBasePointer *pointer, void *blockIndex) __asm__("FUN_08cb56dc");
    virtual CHeapManagement *getManagement();

    static CGdbRefTableDirectory *create(CHeapObjectBasePointer *pointer, int tableAmount, int firstTable,
                                         const char *initFrom, CGdb *gdb) __asm__("FUN_08cb5398");
    void freeAll() __asm__("FUN_08cb54a0");
    CGdbRefTablePointer getRefTable(int blockIndex, int loadAndWait, int *outLayer234) __asm__("FUN_08cb55f4");

private:
    CGdb *m_gdb;
    CGdbRefTableEntry *m_tables;
    int m_numberOfRefTables;
    int m_firstTable;
    int m_lowestLoaded;
    const char *m_initFrom;
};

class CGdbRefTableDirectoryPointer : public CHeapObjectPointer {
public:
    CGdbRefTableDirectoryPointer();
    CGdbRefTableDirectoryPointer(CHeapObjectBasePointer &pointer);
    CGdbRefTableDirectoryPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                                 int context);
    CGdbRefTableDirectoryPointer(const CGdbRefTableDirectoryPointer &other) : CHeapObjectPointer(other) {}

    CGdbRefTableDirectory *operator->() const __asm__("FUN_08cb4c4c");
};

#endif
