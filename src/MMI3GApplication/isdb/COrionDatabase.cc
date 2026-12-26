/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec memcpy=0x08049910 strcpy=0x08048cd0 memcmp=0x0804b44c _ZdlPv=0x0807e414 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _ZN9CSqueezerD1Ev=0x0924b170 _ZN14COrionDatabaseC1EPK11COrionModelP13CHeapJobQueueP12COrionStream=0x08cdfa8c _ZN14COrionDatabaseD1Ev=0x08cdfb18 _ZN14COrionDatabaseD0Ev=0x08cdfb84 _ZTV14COrionDatabase=0x09828748 _ZTV17COrionIndexLoader=0x09828728 _ZTV21COrionContainerLoader=0x09828738 */
#include "COrionDatabase.h"
#include "CGnTrace.h"

extern "C" char *strcpy(char *target, const char *source);
int compareBytes(const void *first, const void *second, unsigned size) __asm__("memcmp");
extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const COrionName orionHeaderName __asm__("d_0982878c");
extern const COrionName orionFormatName __asm__("d_0982877c");

extern const COrionName orionRevisionName __asm__("d_0982879c");

extern const CGnTraceContext traceValidate __asm__("d_09828e84");
extern const CGnTraceContext traceCreate __asm__("d_09828e90");
extern const char s_cOrionDatabaseMSqueezerMutex[] __asm__("s_098288bc");
extern const char s_orionDatabase[] __asm__("s_09828920");
extern const char s_status[] __asm__("s_0982880c");
extern const char s_canNotCreateCHeapLoadableMemory[] __asm__("s_0982894c");
extern const char s_loadingHeaderFailed[] __asm__("s_09828970");
extern const char s_createDatabase[] __asm__("s_098289a0");
extern const char s_headerIdentificationFailed[] __asm__("s_098289b8");
extern const char s_headerIdentification[] __asm__("s_098289d8");
extern const char s_endianFailed[] __asm__("s_09828a1c");
extern const char s_endian[] __asm__("s_09828a2c");
extern const char s_headerVersion[] __asm__("s_09828a7c");
extern const char s_headerSizeFailed[] __asm__("s_09828a98");
extern const char s_headerSize[] __asm__("s_09828aac");
extern const char s_engineIdentificationFailed[] __asm__("s_09828af4");
extern const char s_engineIdentification[] __asm__("s_09828b14");
extern const char s_unknownModel[] __asm__("s_09828b78");
extern const char s_descriptionNotNull[] __asm__("s_09828b88");
extern const char s_timestamp[] __asm__("s_09828b9c");
extern const char s_oldEndian[] __asm__("s_09828bac");
extern const char s_oldHeaderSize[] __asm__("s_09828bfc");
extern const char s_oldEngineIdentification[] __asm__("s_09828c44");
extern const char s_headerVersionFailed[] __asm__("s_09828ca8");
extern const char s_false[] __asm__("s_09828ccc");
extern const char s_loadingRevisionFailed[] __asm__("s_09828cd4");
extern const char s_revisionIdentificationFailed[] __asm__("s_09828cec");
extern const char s_revisionIdentification[] __asm__("s_09828d0c");
extern const char s_revisionSizeFailed[] __asm__("s_09828d54");
extern const char s_revisionSize[] __asm__("s_09828d6c");
extern const char s_revisionVersion[] __asm__("s_09828d8c");
extern const char s_revisionVersionFailed[] __asm__("s_09828dac");
extern const char s_canNotCreateSqueezer[] __asm__("s_09828dd0");
extern const char s_canNotInstantiateDatabase[] __asm__("s_09828dec");
extern const char s_databaseNotNull[] __asm__("s_09828e10");

static inline int isDifferentText(const char *first, const char *second, unsigned length)
{
    return compareBytes(first, second, length) != 0;
}

inline int COrionName::isDifferent(const COrionName &other) const
{
    if (m_length != other.m_length)
        return 1;
    return isDifferentText(m_text, other.m_text, m_length);
}

static inline int isEqual(const COrionName &first, const COrionName &second)
{
    return first.m_length == second.m_length && !compareBytes(first.m_text, second.m_text, first.m_length);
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

COrionDatabase::COrionDatabase(const COrionModel *model, CHeapJobQueue *jobQueue, COrionStream *stream)
    : CHeapObject(38, 0), m_jobQueue(jobQueue), m_stream(stream), m_model(model), m_squeezer(0), m_squeezerMutex(s_cOrionDatabaseMSqueezerMutex)
{
    CGnTraceNull nullTrace;
    m_version.m_major = 0;
    m_version.m_minor = 0;
    m_version.m_build = 0;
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

int COrionDatabase::validate(CHeapManagement *heap, COrionStream *stream, COrionInfo *const info)
{
    CGnTraceScope trace(&traceValidate);
    COrionMemoryPointer memory;
    int status = CHeapLoadableMemory::create(COrionHeader::HeaderSize, heap, stream, &memory);
    if (!status) {
        GN_ASSERT(&traceValidate, GnError, 441, s_status, (s_canNotCreateCHeapLoadableMemory));
        return 0;
    }
    status = memory.getMemory()->load(0, COrionHeader::HeaderSize);
    if (!status) {
        GN_ASSERT(&traceValidate, GnError, 450, s_status, (s_loadingHeaderFailed));
        return 0;
    }
    const COrionHeader *header = (const COrionHeader *)memory.getMemory()->getData();
    if (orionHeaderName.isDifferent(header->m_name))
        return 0;
    if (header->m_version.m_major == 4 && header->m_version.m_minor <= 4) {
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
    } else if (header->m_version.m_major == 1 || header->m_version.m_major == 2 ||
               (header->m_version.m_major == 3 && header->m_version.m_minor <= 5)) {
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

bool createDatabase(CHeapManagement *const heap, COrionStream *const stream, CHeapObjectPointer &database)
{
    CGnTraceScope trace(&traceCreate);
    COrionMemoryPointer headerMemory;
    COrionMemoryPointer revisionMemory;
    GN_TRACE(&traceCreate, GnInfo, (s_createDatabase));
    int status = CHeapLoadableMemory::create(COrionHeader::HeaderSize, heap, stream, &headerMemory);
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 231, s_status, (s_canNotCreateCHeapLoadableMemory));
        return false;
    }
    status = headerMemory.getMemory()->load(0, COrionHeader::HeaderSize);
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 240, s_status, (s_loadingHeaderFailed));
        return false;
    }
    const COrionHeader *header = (const COrionHeader *)headerMemory.getMemory()->getData();
    if (orionHeaderName.isDifferent(header->m_name)) {
        if (!isEqual(orionHeaderName, header->m_name))
            GN_ASSERT(&traceCreate, GnError, 249, s_headerIdentification, (s_headerIdentificationFailed));
        return false;
    }
    const COrionModel *model;
    if (header->m_version.m_major == 4 && header->m_version.m_minor <= 4) {
        if (header->m_byteOrder != COrionHeader::LittleEndian) {
            GN_ASSERT(&traceCreate, GnError, 260, s_endian, (s_endianFailed));
            return false;
        }
        GN_TRACE(&traceCreate, GnInfo, (s_headerVersion, header->m_version.m_major, header->m_version.m_minor, header->m_version.m_build));
        if (header->m_size != COrionHeader::HeaderSize) {
            GN_ASSERT(&traceCreate, GnError, 269, s_headerSize, (s_headerSizeFailed));
            return false;
        }
        if (orionFormatName.isDifferent(header->m_format)) {
            if (!isEqual(orionFormatName, header->m_format))
                GN_ASSERT(&traceCreate, GnError, 276, s_engineIdentification, (s_engineIdentificationFailed));
            return false;
        }
        model = findOrionModel(header->m_databaseName);
        if (!model) {
            GN_ASSERT(&traceCreate, GnError, 285, s_descriptionNotNull, (s_unknownModel));
            return false;
        }
        GN_TRACE(&traceCreate, GnInfo, (s_timestamp, header->m_creationTime));
    } else if (header->m_version.m_major == 1 || header->m_version.m_major == 2 ||
               (header->m_version.m_major == 3 && header->m_version.m_minor <= 5)) {
        if (header->m_byteOrder != COrionHeader::LittleEndian) {
            GN_ASSERT(&traceCreate, GnError, 306, s_oldEndian, (s_endianFailed));
            return false;
        }
        GN_TRACE(&traceCreate, GnInfo, (s_headerVersion, header->m_version.m_major, header->m_version.m_minor, header->m_version.m_build));
        if (header->m_size != COrionHeader::HeaderSize) {
            GN_ASSERT(&traceCreate, GnError, 315, s_oldHeaderSize, (s_headerSizeFailed));
            return false;
        }
        if (orionFormatName.isDifferent(header->m_format)) {
            if (!isEqual(orionFormatName, header->m_format))
                GN_ASSERT(&traceCreate, GnError, 322, s_oldEngineIdentification, (s_engineIdentificationFailed));
            return false;
        }
        model = findOrionModel(header->m_databaseName);
        if (!model) {
            GN_ASSERT(&traceCreate, GnError, 331, s_descriptionNotNull, (s_unknownModel));
            return false;
        }
    } else {
        GN_ASSERT(&traceCreate, GnError, 338, s_false, (s_headerVersionFailed, header->m_version.m_major, header->m_version.m_minor, header->m_version.m_build));
        return false;
    }
    status = CHeapLoadableMemory::create(COrionRevision::RevisionSize, heap, stream, &revisionMemory);
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 347, s_status, (s_canNotCreateCHeapLoadableMemory));
        return false;
    }
    status = revisionMemory.getMemory()->load(COrionHeader::HeaderSize, COrionRevision::RevisionSize);
    const COrionRevision *revision = (const COrionRevision *)revisionMemory.getMemory()->getData();
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 358, s_status, (s_loadingRevisionFailed));
        return false;
    }
    if (orionRevisionName.isDifferent(revision->m_name)) {
        if (!isEqual(orionRevisionName, revision->m_name))
            GN_ASSERT(&traceCreate, GnError, 365, s_revisionIdentification, (s_revisionIdentificationFailed));
        return false;
    }
    if (revision->m_size != COrionRevision::RevisionSize) {
        GN_ASSERT(&traceCreate, GnError, 372, s_revisionSize, (s_revisionSizeFailed));
        return false;
    }
    if (header->m_version.m_major == 1 || header->m_version.m_major == 2 ||
        (header->m_version.m_major == 3 && header->m_version.m_minor <= 5) ||
        (header->m_version.m_major == 4 && header->m_version.m_minor <= 4)) {
        GN_TRACE(&traceCreate, GnInfo, (s_revisionVersion, revision->m_version.m_major, revision->m_version.m_minor, revision->m_version.m_build));
    } else {
        GN_ASSERT(&traceCreate, GnError, 385, s_false, (s_revisionVersionFailed, revision->m_version.m_major, revision->m_version.m_minor, revision->m_version.m_build));
        return false;
    }
    CSqueezer *squeezer = 0;
    status = CSqueezer::create(CSqueezer::EInflate, squeezer);
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 396, s_status, (s_canNotCreateSqueezer));
        return false;
    }
    COrionDatabase *object = new (heap, 0) COrionDatabase(model, heap, stream);
    if (!object) {
        GN_ASSERT(&traceCreate, GnError, 406, s_databaseNotNull, (s_canNotInstantiateDatabase));
        delete squeezer;
        return false;
    }
    object->m_squeezer = squeezer;
    object->m_version = header->m_version;
    object->m_root.m_range.m_offset = revision->m_rootOffset;
    object->m_root.m_range.m_size = revision->m_rootSize;
    database.set(object);
    return true;
}

const COrionModel *findOrionModel(const COrionName &name)
{
    orionModelMutex.lock();
    for (unsigned index = 0; index < orionModelAmount; index++) {
        const COrionModel *model = orionModels[index];
        if (name.m_length == model->m_name.m_length && !compareBytes(name.m_text, model->m_name.m_text, name.m_length)) {
            orionModelMutex.unlock();
            return model;
        }
    }
    orionModelMutex.unlock();
    return 0;
}
