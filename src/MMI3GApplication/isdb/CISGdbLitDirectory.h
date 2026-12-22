#ifndef CISGDBLITDIRECTORY_H
#define CISGDBLITDIRECTORY_H

#include "CHeapJobBase.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"
#include "CISLitDatabaseIterator.h"

#pragma interface

class CISGdbLitMainDirectory;

class CISGdbLitBlockUser {
public:
    virtual int lockBlock(int blockNumber, const char **data, int *size, CISLitCursorTable **cursors) = 0;
    virtual void unlockBlock(int lockId) = 0;
    virtual CHeapManagement *getManagement() = 0;
    virtual int getAttributes() = 0;
    virtual int getPriority();
    virtual int startAccess() = 0;
    virtual int stopAccess() = 0;
};

class CISLitDecompressor {
public:
    virtual int decompress(char *target, int size, int offset, unsigned compression) = 0;
};

CISLitDecompressor *getLitDecompressor(unsigned compression) __asm__("FUN_08cc6224");

class CISGdbLitBlock : public CHeapObject {
public:
    CISGdbLitBlock(CHeapObjectBasePointer *pointer, int dataSize, unsigned compressedSize, unsigned char compression);
    virtual ~CISGdbLitBlock();
    virtual void onLoaded(CHeapJobBase *job) __asm__("FUN_08cc7274");
    int recover(int addressDifference) __asm__("FUN_08cc7328");

    CISLitCursorTable *getCursors() { return &m_cursors; }
    char *getData() { return m_data; }
    char *getPacked(unsigned size, unsigned compressedSize) { return m_data + (size - compressedSize); }

    CISLitCursorTable m_cursors;
    char *m_data;
    int m_dataSize;
    unsigned m_packing;
};

struct CISGdbLitBlockEntry {
    CISGdbLitBlockEntry();
    ~CISGdbLitBlockEntry();

    unsigned getSize() const __asm__("FUN_08cc61ea");
    unsigned getCompressedSize() const __asm__("FUN_08cc61fe");
    unsigned long long getOffset() const __asm__("FUN_08cc620e");
    unsigned getUncompressedSize() const __asm__("FUN_08cc6ae0");

    unsigned short m_compressedSize;
    unsigned short m_size;
    unsigned char m_compressedSizeHigh;
    unsigned char m_sizeHigh;
    unsigned char m_flags;
    unsigned char m_offsetHigh;
    unsigned m_offset;
    CHeapObjectBasePointer m_block;
};

class CISGdbLitBlockPointer : public CHeapObjectPointer {
public:
    CISGdbLitBlockPointer() {}
    CISGdbLitBlockPointer(CHeapObjectBasePointer &pointer);
    CISGdbLitBlockPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context);
    CISGdbLitBlockPointer(const CISGdbLitBlockPointer &other) : CHeapObjectPointer(other) {}

    CISGdbLitBlock *operator->() const { return (CISGdbLitBlock *)m_object; }
};

class CISGdbLitDirectory : public CHeapObject, public CHeapObjectLoader {
public:
    CISGdbLitDirectory(CHeapObjectBasePointer *pointer, int blockAmount, int firstBlock, short entrySize, unsigned char levelAmount,
                       unsigned char formatVersion, unsigned char codePage, unsigned char compression,
                       unsigned char isExternal, int attributes,
                       CISGdbLitMainDirectory *mainDirectory);
    virtual ~CISGdbLitDirectory();
    virtual int isInUse() __asm__("FUN_08cc6e08");
    virtual void move(CHeapObject *target) __asm__("FUN_08cc6e58");
    virtual void onLoaded(CHeapJobBase *job) __asm__("FUN_08cc6274");
    virtual void getDescription(char *description) __asm__("FUN_08cc6ed0");
    virtual int load(CHeapObjectBasePointer *pointer, void *blockIndex) __asm__("FUN_08cc6af8");
    virtual CHeapManagement *getManagement();

    static CISGdbLitDirectory *create(CHeapObjectBasePointer *pointer, int blockAmount, int firstBlock, short entrySize,
                                      unsigned char levelAmount, unsigned char formatVersion, unsigned char codePage,
                                      unsigned char compression, unsigned char isExternal, int attributes, CISGdbLitMainDirectory *mainDirectory)
        __asm__("FUN_08cc70e4");
    void freeAll() __asm__("FUN_08cc623c");
    int recover(int addressDifference) __asm__("FUN_08cc6774");
    void getDataBlock(short blockIndex, unsigned long long *offset, int *size) __asm__("FUN_08cc68c4");
    CISGdbLitBlockPointer getLitBlock(short blockIndex, int loadAndWait) __asm__("FUN_08cc6970");

    CISGdbLitMainDirectory *m_mainDirectory;
    CISGdbLitBlockEntry *m_litBlocks;
    int m_numberOfLitBlocks;
    short m_entrySize;
    char m_levelAmount;
    char m_formatVersion;
    char m_codePage;
    char m_compression;
    char m_isExternal;
    int m_firstBlock;
    int m_loadedBlocks;
    int m_attributes;
};

class CISGdbLitDirectoryPointer : public CHeapObjectPointer {
public:
    CISGdbLitDirectoryPointer();
    CISGdbLitDirectoryPointer(CHeapObjectBasePointer &pointer);
    CISGdbLitDirectoryPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context);
    CISGdbLitDirectoryPointer(const CISGdbLitDirectoryPointer &other) : CHeapObjectPointer(other) {}

    CISGdbLitDirectory *operator->() const __asm__("FUN_08cc4e72");
};

#endif
