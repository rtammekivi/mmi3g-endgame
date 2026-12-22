#ifndef CORIONDATABASE_H
#define CORIONDATABASE_H

#include "CHeapJobBase.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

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

class COrionSqueezer {
public:
    ~COrionSqueezer();

    void *m_state;
};

struct COrionName {
    int isDifferent(const COrionName &other) const;
    COrionName &operator=(const COrionName &other);

    unsigned char m_length;
    char m_text[15];
};

struct COrionHeader {
    enum { HeaderSize = 4096, LittleEndian = 'l' };

    COrionName m_name;
    unsigned m_size;
    unsigned char m_majorVersion;
    unsigned char m_minorVersion;
    char m_22[2];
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
    COrionDatabase(COrionStream *extraStream, CHeapJobQueue *jobQueue, COrionStream *stream);
    virtual ~COrionDatabase();
    virtual int isFree() __asm__("FUN_08cdfbfc");
    virtual void getDescription(char *description) __asm__("FUN_08cdfc30");

    static int validate(COrionStream *stream, int databaseOffset, COrionInfo *info) __asm__("FUN_08cdfc54");

    CHeapJobQueue *m_jobQueue;
    COrionStream *m_stream;
    COrionIndexLoader m_indexLoader;
    COrionContainerLoader m_containerLoader;
    COrionStream *m_extraStream;
    char m_squeezeType;
    char m_indexType;
    short m_50;
    COrionRoot m_root;
    COrionSqueezer *m_squeezer;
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

    static int create(unsigned size, COrionStream *stream, int offset, COrionMemoryPointer *memory) __asm__("FUN_092536c4");
    int load(int offset, int position, unsigned size) __asm__("FUN_09253780");
};

struct COrionModel {
    COrionName m_name;
};

const COrionModel *findOrionModel(const COrionName &name) __asm__("FUN_08cdf7c8");

int getOrionTime() __asm__("FUN_080b54bc");

#endif
