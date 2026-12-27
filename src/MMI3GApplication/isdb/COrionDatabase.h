#ifndef CORIONDATABASE_H
#define CORIONDATABASE_H

#include "CHeapJobBase.h"
#include "CHeapObject.h"
#include "CHeapManagement.h"
#include "CHeapObjectPointer.h"
#include "CSqueezer.h"

#pragma interface

class COrionDatabase;
class COrionIndex;

struct COrionRange {
    unsigned long long m_offset;
    unsigned m_size;
};

struct COrionLoadContext {
    const COrionRange *m_range;
    COrionIndex *m_parent;
};

class COrionJob : public CHeapJobBase {
public:
    virtual void release() = 0;
};

class COrionIndexLoader : public CHeapObjectLoader {
public:
    virtual int load(CHeapObjectBasePointer *pointer, void *context) __asm__("FUN_08cdf848");
    virtual CHeapManagement *getManagement() __asm__("FUN_08cdf960");
};

class COrionContainerLoader : public CHeapObjectLoader {
public:
    virtual int load(CHeapObjectBasePointer *pointer, void *context) __asm__("FUN_08cdf968");
    virtual CHeapManagement *getManagement() __asm__("FUN_08cdfa84");
};

class COrionStream {
public:
    virtual ~COrionStream();
    virtual void addReference() = 0;
    virtual void removeReference() = 0;
    virtual void release() = 0;
};

struct COrionName {
    int isDifferent(const COrionName &other) const;
    COrionName &operator=(const COrionName &other);

    unsigned char m_length;
    char m_text[15];
};

struct COrionVersion {
    unsigned char m_major;
    unsigned char m_minor;
    unsigned short m_build;
};

struct COrionHeader {
    enum { HeaderSize = 4096, LittleEndian = 'l' };

    COrionName m_name;
    unsigned m_size;
    COrionVersion m_version;
    char m_byteOrder;
    char m_25;
    char m_squeezeType;
    char m_indexType;
    char m_28[4];
    COrionName m_format;
    COrionName m_databaseName;
    unsigned long long m_creationTime;
    unsigned long long m_databaseSize;
    unsigned long long m_indexOffset;
    unsigned long long m_indexSize;
};

struct COrionRevision {
    enum { RevisionSize = 4096 };

    COrionName m_name;
    unsigned m_size;
    COrionVersion m_version;
    unsigned m_24;
    unsigned m_rootSize;
    unsigned long long m_rootOffset;
};

struct COrionModel {
    COrionName m_name;
};

struct COrionInfo {
    COrionName m_databaseName;
    unsigned long long m_creationTime;
    unsigned long long m_databaseSize;
    unsigned long long m_indexOffset;
    unsigned long long m_indexSize;
    char m_squeezeType;
    char m_indexType;
};

struct COrionRoot {
    COrionRoot()
    {
        m_range.m_offset = 0;
        m_range.m_size = 0;
    }

    COrionRange m_range;
    CHeapObjectBasePointer m_index;
};

class COrionDatabase : public CHeapObject {
public:
    COrionDatabase(const COrionModel *model, CHeapJobQueue *jobQueue, COrionStream *stream);
    virtual ~COrionDatabase();
    virtual int isFree() __asm__("FUN_08cdfbfc");
    virtual void getDescription(char *description) __asm__("FUN_08cdfc30");

    static int validate(CHeapManagement *heap, COrionStream *stream, COrionInfo *info) __asm__("FUN_08cdfc54");

    CHeapJobQueue *m_jobQueue;
    COrionStream *m_stream;
    COrionIndexLoader m_indexLoader;
    COrionContainerLoader m_containerLoader;
    const COrionModel *m_model;
    COrionVersion m_version;
    COrionRoot m_root;
    CSqueezer *m_squeezer;
    CMutex m_squeezerMutex;
};

int createOrionIndexJob(unsigned long long offset, unsigned size, COrionDatabase *database, COrionIndex *parent,
                        COrionJob **job) __asm__("FUN_08ce1144");
int createOrionContainerJob(unsigned long long offset, unsigned size, COrionDatabase *database, COrionIndex *parent,
                            COrionJob **job) __asm__("FUN_08ce0c00");

class COrionMemoryPointer : public CHeapObjectPointer {
public:
    COrionMemoryPointer() {}

    class CHeapLoadableMemory *getMemory() const { return (class CHeapLoadableMemory *)m_object; }
};

class CHeapLoadableMemory : public CHeapObject {
public:
    CHeapLoadableMemory();
    virtual ~CHeapLoadableMemory();
    virtual void slot11() = 0;
    virtual const char *getData() = 0;

    static int create(unsigned size, CHeapManagement *heap, COrionStream *stream, COrionMemoryPointer *memory) __asm__("FUN_092536c4");
    int load(unsigned long long offset, unsigned size) __asm__("FUN_09253780");
};

const COrionModel *findOrionModel(const COrionName &name) __asm__("FUN_08cdf7c8");

bool createDatabase(CHeapManagement *heap, COrionStream *stream, CHeapObjectPointer &database) __asm__("FUN_08cdff5c");

int getOrionTime() __asm__("FUN_080b54bc");

#endif
