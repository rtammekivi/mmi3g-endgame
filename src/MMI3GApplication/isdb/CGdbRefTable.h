#ifndef CGDBREFTABLE_H
#define CGDBREFTABLE_H

#include "CHeapJobBase.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;
class CGdbLineRef;
class CGdbMissingBlocks;

struct CGdbRefTableEntry {
    CGdbRefTableEntry();
    ~CGdbRefTableEntry();

    int getSize(const CGdb *gdb) const __asm__("FUN_08cb70c0");

    unsigned m_offset;
    int m_size;
    CHeapObjectBasePointer m_table;
};

class CGdbRefTable : public CHeapObject {
public:
    CGdbRefTable(CHeapObjectBasePointer *pointer, char levelAmount, char formatVersion, int isExternal,
                 unsigned short blockNumber);
    virtual ~CGdbRefTable();

    virtual void onLoaded(CHeapJobBase *job) __asm__("FUN_08cb5b14");

    unsigned char *getData() __asm__("FUN_08cb6524");
    int findReferences(short level, unsigned twid, CGdbLineRef *references, int maximumReferences,
                       CGdbMissingBlocks *missingBlocks) __asm__("FUN_08cb5cf0");

private:
    unsigned char *m_data;
    char m_level;
    char m_levelAmount;
    char m_formatVersion;
    int m_isExternal;
    unsigned short m_blockNumber;
    unsigned short *m_offsets;
    char m_48;
    char m_49;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
};

class CGdbRefTablePointer : public CHeapObjectPointer {
public:
    CGdbRefTablePointer() {}
    CGdbRefTablePointer(CHeapObjectBasePointer &pointer);
    CGdbRefTablePointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context);
    CGdbRefTablePointer(const CGdbRefTablePointer &other) : CHeapObjectPointer(other) {}

    CGdbRefTable *operator->() const { return (CGdbRefTable *)m_object; }
};

#endif
