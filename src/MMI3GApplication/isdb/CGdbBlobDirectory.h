#ifndef CGDBBLOBDIRECTORY_H
#define CGDBBLOBDIRECTORY_H

#include "CGdb.h"
#include "CGdbBlob.h"

#pragma interface

class CGdbBlobDirectory : public CHeapObject, public CHeapObjectLoader {
public:
    CGdbBlobDirectory(int blobAmount, CGdb *gdb);
    virtual ~CGdbBlobDirectory();
    virtual int load(CHeapObjectBasePointer *pointer, void *blobIndex) __asm__("FUN_08cb0c4c");
    virtual CHeapManagement *getManagement();

    static CGdbBlobDirectory *create(int blobAmount, CGdb *gdb) __asm__("FUN_08cb0828");
    void freeAll() __asm__("FUN_08cb092c");
    bool loadDirectory(int offset, int size, int isExternal, int firstBlob) __asm__("FUN_08cb0964");
    int findBlob(int type, int startAfter) const __asm__("FUN_08cb0dcc");
    CGdbBlobPointer getBlob(int blobIndex, int loadAndWait) __asm__("FUN_08cb0b38");

private:
    CGdb *m_gdb;
    CGdbBlobEntry *m_blobs;
    int m_numberOfBlobs;
    int m_internalBlobs;
    int m_directoryOffset;
    int m_directorySize;
};

#endif
