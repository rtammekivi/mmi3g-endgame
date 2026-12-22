#ifndef CGDBREFTABLEMAINDIRECTORY_H
#define CGDBREFTABLEMAINDIRECTORY_H

#include "CGdbRefTableDirectory.h"

#pragma interface

class CGdb;

class CGdbRefTableMainDirectory : public CHeapObject, public CHeapObjectLoader {
public:
    enum { TablesPerDirectory = 256, MaximumDirectoryAmount = 256, UsedDirectoryAmount = 128 };

    CGdbRefTableMainDirectory(int refTableAmount, int offset, int size, CGdb *gdb);
    virtual ~CGdbRefTableMainDirectory();
    virtual int load(CHeapObjectBasePointer *pointer, void *directoryIndex) __asm__("FUN_08cb4fd4");
    virtual CHeapManagement *getManagement();

    void freeAll() __asm__("FUN_08cb5264");
    CGdbRefTableDirectoryPointer getDirectory(int directoryIndex, int loadAndWait) __asm__("FUN_08cb4da0");
    void getDirectoryRange(int directoryIndex, int *offset, int *size, int *tableAmount) __asm__("FUN_08cb4e40");
    CGdbRefTablePointer getRefTable(int blockIndex, int loadAndWait, int *outLayer234) __asm__("FUN_08cb4e78");

private:
    CGdb *m_gdb;
    CHeapObjectBasePointer m_directories[MaximumDirectoryAmount];
    int m_numberOfRefTables;
    int m_offset;
    int m_size;
};

#endif
