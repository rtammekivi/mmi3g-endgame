#ifndef CISGDBLITMAINDIRECTORY_H
#define CISGDBLITMAINDIRECTORY_H

#include "CDataBuffer.h"
#include "CGdbLoader.h"
#include "CISGdbLitDirectory.h"

#pragma interface

class CISGdbLitTables {
public:
    CISGdbLitTables() __asm__("FUN_08cc4e28");

    unsigned m_type;
    int m_blockAmount;
    const void *m_attributes;
};

class CISGdbLitMainDirectory : public CHeapObject, public CISGdbLitBlockUser, public CHeapObjectLoader {
public:
    enum { BlocksPerDirectory = 256, LockedBlockAmount = 40 };

    CISGdbLitMainDirectory(int blockAmount, short entrySize, int offset, int size, unsigned type,
                           CGdbLoader *loader, CHeapJobQueue *jobQueue);
    virtual ~CISGdbLitMainDirectory();
    static CISGdbLitMainDirectory *openLit(CGdbLoader *loader, CHeapJobQueue *queue, int &error,
                                           unsigned long long fileSize) __asm__("FUN_08cc4f58");
    virtual void getDescription(char *description);
    virtual void destroy();
    virtual CHeapManagement *getManagement();
    virtual int lockBlock(int blockNumber, const char **data, int *size, CISLitCursorTable **cursors) __asm__("FUN_08cc5f94");
    virtual void unlockBlock(int lockId) __asm__("FUN_08cc60a4");
    virtual int getAttributes();
    virtual CHeapManagement *getLoaderManagement();
    virtual int startAccess();
    virtual int stopAccess();
    virtual int load(CHeapObjectBasePointer *pointer, void *directoryIndex) __asm__("FUN_08cc5c70");

    CGdbLoader *getLoader() const { return m_loader; }
    int getNumberOfDirectories() const { return (m_numberOfLitBlocks + 255) >> 8; }
    void freeAll() __asm__("FUN_08cc5ee8");
    int recover(int addressDifference) __asm__("FUN_08cc5794");
    CISGdbLitDirectoryPointer getDirectory(int directoryIndex, int loadAndWait) __asm__("FUN_08cc58e0");
    CISGdbLitBlockPointer getLitBlock(int blockNumber, int loadAndWait) __asm__("FUN_08cc5978");
    void getBlockInfo(int blockNumber, int *isLoaded, int *size) __asm__("FUN_08cc5ac0");
    void getDirectoryRange(int directoryIndex, int *offset, int *size, int *blockAmount) __asm__("FUN_08cc5c30");

    CGdbLoader *m_loader;
    CHeapJobQueue *m_jobQueue;
    int m_44;
    CISGdbLitTables m_tables;
    int m_numberOfLitBlocks;
    short m_entrySize;
    char m_skippedSize;
    char m_offsetFormat;
    char m_compressedSizeFormat;
    char m_sizeFormat;
    char m_flagsFormat;
    int m_offset;
    int m_lockedBlocks[LockedBlockAmount];
    int m_lockedBlockAmount;
    CHeapObjectBasePointer m_directories[1];
};

class CISGdbLitMainDirectoryPointer : public CHeapObjectPointer {
public:
    CISGdbLitMainDirectoryPointer(const CISGdbLitMainDirectoryPointer &other);
};

#endif
