#ifndef CXACFE_H
#define CXACFE_H

#pragma interface

#include "CXacDb.h"

struct SXacFeEntry {
    SXacFeEntry();

    int m_offset;
    int m_size;
    CHeapObjectBasePointer m_pointer;
};

class CXacFe : public CHeapObject {
public:
    enum { Type = 34, EntryAmount = 8 };

    CXacFe(CXacDb *database, SXacFeature *feature);
    virtual ~CXacFe();
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static CXacFe *create(CXacDb *database, SXacFeature *feature, const char *fileName, int offset, int size)
        __asm__("FUN_08cf541c");
    void initialize(CHeapJobBase *job) __asm__("FUN_08cf5520");
    Bool recoverPointers(int offset) __asm__("FUN_08cf56d0");
    Bool checkIsFree() __asm__("FUN_08cf57ac");
    void resetPointers() __asm__("FUN_08cf6020");

    CXacDb *m_database;
    SXacFeature *m_feature;
    char m_36[4];
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    SXacFeEntry m_entries[EntryAmount];
    SXacFeEntry *m_blocks;
    int m_196;
    CHeapObjectBasePointer m_pointers[2];
    CHeapObjectBasePointer m_216;
    CHeapObjectBasePointer m_224;
    CHeapObjectBasePointer m_232;
};

#endif
