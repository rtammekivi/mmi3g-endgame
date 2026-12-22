/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec memcpy=0x08049910 strcpy=0x08048cd0 memcmp=0x0804b44c _ZdlPv=0x0807e414 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _ZN14COrionSqueezerD1Ev=0x0924b170 _ZN14COrionDatabaseC1EP12COrionStreamP13CHeapJobQueueS1_=0x08cdfa8c _ZN14COrionDatabaseD1Ev=0x08cdfb18 _ZN14COrionDatabaseD0Ev=0x08cdfb84 _ZTV14COrionDatabase=0x09828748 _ZTV17COrionIndexLoader=0x09828728 _ZTV21COrionContainerLoader=0x09828738 */
#include "COrionDatabase.h"
#include "CGnTrace.h"

extern "C" char *strcpy(char *target, const char *source);
extern "C" int memcmp(const void *first, const void *second, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const COrionName orionHeaderName __asm__("d_0982878c");
extern const COrionName orionFormatName __asm__("d_0982877c");

extern const CGnTraceContext traceValidate __asm__("d_09828e84");
extern const char s_cOrionDatabaseMSqueezerMutex[] __asm__("s_098288bc");
extern const char s_orionDatabase[] __asm__("s_09828920");
extern const char s_status[] __asm__("s_0982880c");
extern const char s_canNotCreateCHeapLoadableMemory[] __asm__("s_0982894c");
extern const char s_loadingHeaderFailed[] __asm__("s_09828970");

static inline int isDifferentText(const char *first, const char *second, unsigned length)
{
    return memcmp(first, second, length) != 0;
}

inline int COrionName::isDifferent(const COrionName &other) const
{
    if (m_length != other.m_length)
        return 1;
    return isDifferentText(m_text, other.m_text, m_length);
}

inline COrionName &COrionName::operator=(const COrionName &other)
{
    m_length = other.m_length;
    if (other.m_length)
        memcpy(m_text, other.m_text, other.m_length);
    return *this;
}

class CNativeMutex {
public:
    void lock() __asm__("FUN_080b570c");
    void unlock() __asm__("FUN_080b5744");
};

extern CNativeMutex orionModelMutex __asm__("d_09a5ae6c");
extern unsigned orionModelAmount __asm__("d_09a5ae68");
extern const COrionModel *orionModels[] __asm__("d_09d0b3cc");

static inline COrionDatabase *getDatabase(COrionIndexLoader *loader)
{
    return (COrionDatabase *)((char *)loader - 36);
}

static inline COrionDatabase *getDatabase(COrionContainerLoader *loader)
{
    return (COrionDatabase *)((char *)loader - 40);
}

COrionDatabase::COrionDatabase(COrionStream *extraStream, CHeapJobQueue *jobQueue, COrionStream *stream)
    : CHeapObject(38, 0), m_jobQueue(jobQueue), m_stream(stream), m_extraStream(extraStream), m_squeezer(0), m_squeezerMutex(s_cOrionDatabaseMSqueezerMutex)
{
    CGnTraceNull nullTrace;
    m_squeezeType = 0;
    m_indexType = 0;
    m_50 = 0;
}

COrionDatabase::~COrionDatabase()
{
    CGnTraceNull nullTrace;
    delete m_squeezer;
    m_squeezer = 0;
    m_stream->release();
}

int COrionDatabase::isFree()
{
    int isUnreferenced = 0;
    if (m_references == 0 && m_time != -1)
        isUnreferenced = 1;
    int free = isUnreferenced;
    if (free && m_root.m_index.getObject())
        free = m_root.m_index.getObject()->isFree();
    return free;
}

void COrionDatabase::getDescription(char *description)
{
    CGnTraceNull nullTrace;
    if (description)
        strcpy(description, s_orionDatabase);
}

int COrionDatabase::validate(COrionStream *stream, int databaseOffset, COrionInfo *const info)
{
    CGnTraceScope trace(&traceValidate);
    COrionMemoryPointer memory;
    int status = CHeapLoadableMemory::create(COrionHeader::HeaderSize, stream, databaseOffset, &memory);
    if (!status) {
        GN_ASSERT(&traceValidate, GnError, 441, s_status, (s_canNotCreateCHeapLoadableMemory));
        return 0;
    }
    status = memory.getMemory()->load(0, 0, COrionHeader::HeaderSize);
    if (!status) {
        GN_ASSERT(&traceValidate, GnError, 450, s_status, (s_loadingHeaderFailed));
        return 0;
    }
    const COrionHeader *header = (const COrionHeader *)memory.getMemory()->getData();
    if (orionHeaderName.isDifferent(header->m_name))
        return 0;
    if (header->m_majorVersion == 4 && header->m_minorVersion <= 4) {
        if (header->m_byteOrder != COrionHeader::LittleEndian)
            return 0;
        if (header->m_size != COrionHeader::HeaderSize)
            return 0;
        if (orionFormatName.isDifferent(header->m_format))
            return 0;
        info->m_databaseName = header->m_databaseName;
        info->m_creationTime = header->m_creationTime;
        info->m_databaseSize = header->m_databaseSize;
        info->m_indexOffset = header->m_indexOffset;
        info->m_indexSize = header->m_indexSize;
        info->m_squeezeType = header->m_squeezeType;
        info->m_indexType = header->m_indexType;
    } else if (header->m_majorVersion == 1 || header->m_majorVersion == 2 ||
               (header->m_majorVersion == 3 && header->m_minorVersion <= 5)) {
        if (header->m_byteOrder != COrionHeader::LittleEndian)
            return 0;
        if (header->m_size != COrionHeader::HeaderSize)
            return 0;
        if (orionFormatName.isDifferent(header->m_format))
            return 0;
        info->m_databaseName = header->m_databaseName;
        info->m_creationTime = (unsigned)getOrionTime();
        info->m_databaseSize = 0;
        info->m_indexOffset = 0;
        info->m_indexSize = 0;
        info->m_squeezeType = 1;
        info->m_indexType = 0;
    } else {
        return 0;
    }
    return 1;
}

const COrionModel *findOrionModel(const COrionName &name)
{
    orionModelMutex.lock();
    for (unsigned index = 0; index < orionModelAmount; index++) {
        const COrionModel *model = orionModels[index];
        if (name.m_length == model->m_name.m_length && !memcmp(name.m_text, model->m_name.m_text, name.m_length)) {
            orionModelMutex.unlock();
            return model;
        }
    }
    orionModelMutex.unlock();
    return 0;
}
