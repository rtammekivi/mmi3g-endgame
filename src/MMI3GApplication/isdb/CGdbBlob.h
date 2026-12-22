#ifndef CGDBBLOB_H
#define CGDBBLOB_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

struct CGdbBlobEntry {
    CGdbBlobEntry();
    ~CGdbBlobEntry();

    unsigned m_offset;
    int m_size;
    int m_type;
    int m_subType;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    CHeapObjectBasePointer m_blob;
};

class CGdbBlob : public CHeapObject {
public:
    CGdbBlob(CGdbBlobEntry &entry);
    virtual ~CGdbBlob();
    virtual void getDescription(char *buffer) __asm__("FUN_08cb0ea0");

    char *getData() const { return m_data; }

private:
    int m_blobType;
    int m_blobSubType;
    char *m_data;
};

class CGdbBlobPointer : public CHeapObjectPointer {
public:
    CGdbBlobPointer() {}
    CGdbBlobPointer(CHeapObjectBasePointer &pointer);
    CGdbBlobPointer(CHeapObjectBasePointer &pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, int context);
    CGdbBlobPointer(const CGdbBlobPointer &other) : CHeapObjectPointer(other) {}
};

#endif
