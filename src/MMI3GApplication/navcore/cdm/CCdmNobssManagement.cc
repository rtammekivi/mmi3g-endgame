/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memmove=0x0804929c strncpy=0x0804b1ac _ZN19CCdmNobssManagementC1Ev=0x08e8d504 */
enum { DriverCount = 64, DiscCount = 2, LabelSize = 8, TextSize = 100, Alignment = 512, BlockSize = 2048 };
enum { HeaderMagic = 0x43444d48, NobssFailed = -1, NobssMisaligned = -20, InvalidArgument = -22 };

struct SAccessLock {
    int m_state;
    void *m_owner;
};

struct SCdmFile {
    int m_0[2];
    int m_name;
    int m_12;
};

struct SCdmDriverInfo {
    unsigned m_discs;
    char *m_data;
    int m_size;
    int m_priority;
    int m_checksum;
    int m_20;
    int m_24;
    int m_28;
    int m_filesOffset;
    unsigned m_fileCount;
    int m_nobssIndex;
};

struct SCdmNobssHeader {
    int m_magic;
    char *m_memory;
    int m_8;
    int m_directoryCount[DiscCount];
    SCdmDriverInfo m_drivers[DriverCount];
};

struct SCdmNobss {
    int m_checksum;
    SCdmNobssHeader m_header;
};

struct SCdmLabel {
    int m_0[2];
    unsigned char m_id[4];
    unsigned char m_fileCount[4];
    int m_16[2];
    char m_name[LabelSize];
};

struct SCdmSettings {
    int m_navigationBlocks;
    int m_blockSize;
};

class CCdmNobssManagement {
public:
    CCdmNobssManagement();
    char *getMemoryStart() __asm__("FUN_08e8d560");
    int getMemorySize() __asm__("FUN_08e8d5b4");
    const char *describeDriver(const SCdmDriverInfo *driver) __asm__("FUN_08e8d5e8");
    const char *describeDisc(const int *directoryCount) __asm__("FUN_08e8d63c");
    const char *describeLabel(const SCdmLabel *label) __asm__("FUN_08e8d66c");
    void beginUpdate() __asm__("FUN_08e8d6d8");
    void endUpdate() __asm__("FUN_08e8d70c");
    bool checkChecksumOfHeader() __asm__("FUN_08e8d75c");
    void initDriverInfo(SCdmDriverInfo *driver) __asm__("FUN_08e8d7c4");
    void copyDriverInfo(SCdmDriverInfo *target, const SCdmDriverInfo *source) __asm__("FUN_08e8d7ec");
    void initHeader() __asm__("FUN_08e8d808");
    bool adjustPointers() __asm__("FUN_08e8d8ac");
    int checkHeader() __asm__("FUN_08e8d96c");
    void findFreeMemory(char **memory, int *size, int *index) __asm__("FUN_08e8dc20");
    void getFreeMemory(char **memory, int *size) __asm__("FUN_08e8dd14");
    int init() __asm__("FUN_08e8dd90");
    void setDiscs(unsigned index, unsigned discs) __asm__("FUN_08e8defc");
    int getPriority(unsigned index) __asm__("FUN_08e8df64");
    void setDirectoryCount(unsigned disc, int count) __asm__("FUN_08e8dff4");
    char *getData(unsigned index) __asm__("FUN_08e8e08c");
    void setData(unsigned index, char *data) __asm__("FUN_08e8e0d0");
    char *getDataAt(unsigned index, int offset) __asm__("FUN_08e8e12c");
    int getFilesOffset(unsigned index) __asm__("FUN_08e8e20c");
    int getFileCount(unsigned index) __asm__("FUN_08e8e2d8");
    int getSize(unsigned index) __asm__("FUN_08e8e3e8");
    int getNobssIndex(unsigned index, int *nobssIndex) __asm__("FUN_08e8e51c");
    void setPriority(unsigned index, int priority) __asm__("FUN_08e8e574");
    int getNextFile(unsigned index, int offset) __asm__("FUN_08e8dfb0");
    void makeNamesRelative(unsigned index) __asm__("FUN_08e8e5d4");
    void makeNamesAbsolute(unsigned index) __asm__("FUN_08e8e634");
    int collectGarbage() __asm__("FUN_08e8e694");
    int copyNobss(char *target, unsigned size) __asm__("FUN_08e8e89c");
    int restoreNobss(const char *source, unsigned size) __asm__("FUN_08e8e94c");

private:
    int lock(int timeout, const char *name) __asm__("FUN_08e8d4e8");

    SAccessLock m_lock;
    SCdmNobss *m_nobss;
    SCdmNobssHeader *m_header;
    char *m_data;
    char *m_end;
};

extern "C" {
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
void *memmove(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
void print(void *log, const char *format, ...) __asm__("FUN_08e832b0");
int calcChecksum(int seed, const void *data, int size) __asm__("FUN_08e83524");
int formatText(char *target, int size, const char *format, ...) __asm__("FUN_08e85840");
int sleepTicks(int ticks) __asm__("FUN_08e880d8");
int createAccessLock(SAccessLock *lock) __asm__("FUN_08e891f8");
int giveWriteAccess(SAccessLock *lock) __asm__("FUN_08e89524");
int getRequiredMemory() __asm__("FUN_08e8bb50");
const SCdmSettings *getSettings() __asm__("FUN_08e913dc");
const char *getDiscName(unsigned disc) __asm__("FUN_08e99180");
unsigned readLittleEndian(const unsigned char *data) __asm__("FUN_08e9a446");
void reportNobssChange() __asm__("FUN_08e8f950");
int moveDatabaseMemory(unsigned target, unsigned source) __asm__("FUN_08e97c08");
}

#define REPORT(format, code, line, ...) \
    do { \
        print(g_reportLog, format, code, line, __VA_ARGS__); \
    } while (0)

extern char g_errorLog[] __asm__("d_09a5bc04");
extern char g_fatalLog[] __asm__("d_09a5bc14");
extern char g_criticalLog[] __asm__("d_09a5bc24");
extern char g_infoLog[] __asm__("d_09a5bbe4");
extern char g_reportLog[] __asm__("d_09a5b6a4");
extern char g_labelText[] __asm__("d_09d171d0");
extern const unsigned short g_restartDelay __asm__("d_0987991e");
extern const char g_labelFormat[] __asm__("s_09877ba0");
extern const char g_checksumUninitialized[] __asm__("s_09877c20");
extern const char g_checksumDiffers[] __asm__("s_09877c4c");
extern const char g_initHeader[] __asm__("s_09877c6c");
extern const char g_nothingToAdjust[] __asm__("s_09877c88");
extern const char g_allInUse[] __asm__("s_09878044");
extern const char g_entriesInconsistent[] __asm__("s_098780c4");
extern const char g_memoryInconsistent[] __asm__("s_0987814c");
extern const char g_memoryExhausted[] __asm__("s_098781d0");
extern const char g_lockInitFailed[] __asm__("s_09878258");
extern const char g_initName[] __asm__("s_09878274");
extern const char g_noMemory[] __asm__("s_09878294");
extern const char g_initialized[] __asm__("s_098782bc");
extern const char g_misaligned[] __asm__("s_098782ec");
extern const char g_aligned[] __asm__("s_09878368");
extern const char g_discsCleared[] __asm__("s_0987839c");
extern const char g_illegalIndex[] __asm__("s_098783c8");
extern const char g_illegalDisc[] __asm__("s_09878444");
extern const char g_setDirectoryCount[] __asm__("s_098784d0");
extern const char g_noData[] __asm__("s_098784f8");
extern const char g_illegalPriority[] __asm__("s_0987851c");
extern const char g_garbageName[] __asm__("s_098785c0");
extern const char g_driverWithoutOwner[] __asm__("s_098785e0");
extern const char g_nextDriver[] __asm__("s_098785fc");
extern const char g_moveEntry[] __asm__("s_09878620");
extern const char g_copyArguments[] __asm__("s_09878648");
extern const char g_copyNobss[] __asm__("s_09878678");
extern const char g_copyTooSmall[] __asm__("s_098786b0");
extern const char g_restoreArguments[] __asm__("s_098786ec");
extern const char g_restoreNobss[] __asm__("s_09878720");
extern const char g_restoreTooLarge[] __asm__("s_0987875c");

CCdmNobssManagement::CCdmNobssManagement() : m_lock()
{
    m_nobss = 0;
    m_header = 0;
    m_data = 0;
    m_end = 0;
    createAccessLock(&m_lock);
}

int CCdmNobssManagement::getMemorySize()
{
    int blockSize = getSettings()->m_blockSize;
    return blockSize * getSettings()->m_navigationBlocks * BlockSize + (int)sizeof(SCdmNobss);
}

const char *CCdmNobssManagement::describeLabel(const SCdmLabel *label)
{
    char name[LabelSize + 1];
    strncpy(name, label->m_name, LabelSize);
    name[LabelSize] = 0;
    formatText(g_labelText, TextSize, g_labelFormat, name, readLittleEndian(label->m_id),
               readLittleEndian(label->m_fileCount));
    return g_labelText;
}

bool CCdmNobssManagement::checkChecksumOfHeader()
{
    if (!m_nobss || !m_header) {
        print(g_errorLog, g_checksumUninitialized);
        return false;
    }
    int checksum = calcChecksum(0, m_header, sizeof(SCdmNobssHeader));
    if (checksum != m_nobss->m_checksum) {
        print(g_infoLog, g_checksumDiffers, checksum, m_nobss->m_checksum);
        return false;
    }
    return true;
}

void CCdmNobssManagement::initHeader()
{
    print(g_infoLog, g_initHeader);
    beginUpdate();
    memset(m_header, 0, sizeof(SCdmNobssHeader));
    m_header->m_8 = 0;
    int i;
    for (i = 0; i < DiscCount; i++)
        m_header->m_directoryCount[i] = 0;
    for (i = 0; i < DriverCount; i++)
        initDriverInfo(&m_header->m_drivers[i]);
    m_header->m_magic = HeaderMagic;
    m_header->m_memory = getMemoryStart();
    endUpdate();
}

bool CCdmNobssManagement::adjustPointers()
{
    char *oldMemory;
    int offset = getMemoryStart() - (oldMemory = m_header->m_memory);
    if (offset) {
        for (int i = 0; i < DriverCount; i++) {
            if (m_header->m_drivers[i].m_data) {
                m_header->m_drivers[i].m_data += offset;
                unsigned count = m_header->m_drivers[i].m_fileCount;
                SCdmFile *files = (SCdmFile *)(m_header->m_drivers[i].m_data + m_header->m_drivers[i].m_filesOffset);
                for (unsigned file = 0; file < count; file++)
                    files[file].m_name += offset;
                m_header->m_drivers[i].m_checksum =
                    calcChecksum(0, m_header->m_drivers[i].m_data, m_header->m_drivers[i].m_size);
            }
        }
        m_header->m_memory = getMemoryStart();
        endUpdate();
        return true;
    }
    print(g_infoLog, g_nothingToAdjust, oldMemory, getMemoryStart());
    return true;
}

void CCdmNobssManagement::findFreeMemory(char **memory, int *size, int *index)
{
    if (!m_header) {
        if (index)
            *index = 0;
        *memory = 0;
        *size = 0;
        return;
    }
    char *next = m_data;
    for (int i = 0; i < DriverCount; i++) {
        if (!m_header->m_drivers[i].m_discs) {
            if (index)
                *index = i;
            *memory = next;
            *size = m_end - next;
            for (int rest = i; rest < DriverCount; rest++) {
                if (m_header->m_drivers[rest].m_discs) {
                    print(g_reportLog, g_entriesInconsistent, -1, 558);
                    *memory = 0;
                    *size = 0;
                    return;
                }
            }
            return;
        }
        if (m_header->m_drivers[i].m_data != next) {
            print(g_reportLog, g_memoryInconsistent, -1, 569);
            *memory = 0;
            *size = 0;
            return;
        }
        next += m_header->m_drivers[i].m_size;
    }
    print(g_reportLog, g_allInUse, -1, 591);
    if (!index) {
        *memory = next;
        *size = m_end - next;
    } else {
        *index = 0;
        *memory = 0;
        *size = 0;
    }
}

void CCdmNobssManagement::getFreeMemory(char **memory, int *size)
{
    findFreeMemory(memory, size, 0);
    if (*memory) {
        char *aligned = (char *)((unsigned)(*memory + Alignment - 1) & -Alignment);
        unsigned padding = aligned - *memory;
        if (padding >= (unsigned)*size) {
            REPORT(g_memoryExhausted, -1, 631, *memory, *size);
            *memory = 0;
            *size = 0;
        } else {
            *size -= padding;
            *memory = aligned;
            *size &= -BlockSize;
        }
    }
}

int CCdmNobssManagement::init()
{
    if (createAccessLock(&m_lock) < 0) {
        print(g_criticalLog, g_lockInitFailed);
        return NobssFailed;
    }
    int locked = lock(-1, g_initName);
    m_nobss = (SCdmNobss *)getMemoryStart();
    if (!m_nobss) {
        print(g_criticalLog, g_noMemory, getRequiredMemory());
        if (locked >= 0)
            giveWriteAccess(&m_lock);
        return NobssFailed;
    }
    m_header = &m_nobss->m_header;
    m_data = (char *)(m_header + 1);
    m_end = (char *)m_nobss + getMemorySize();
    print(g_infoLog, g_initialized, m_nobss, m_data, m_end);
    if ((int)m_nobss & 3) {
        print(g_fatalLog, g_misaligned, NobssMisaligned, 694);
        sleepTicks(g_restartDelay);
    }
    bool isAligned = false;
    if ((int)m_data & (Alignment - 1)) {
        m_data = (char *)((unsigned)(m_data + Alignment - 1) & -Alignment);
        isAligned = true;
    }
    if ((int)m_end & (Alignment - 1)) {
        m_end = (char *)((unsigned)m_end & -Alignment);
        isAligned = true;
    }
    if (isAligned)
        print(g_infoLog, g_aligned, m_nobss, m_data, m_end);
    checkHeader();
    if (locked >= 0)
        giveWriteAccess(&m_lock);
    return 0;
}

void CCdmNobssManagement::setDiscs(unsigned index, unsigned discs)
{
    beginUpdate();
    m_header->m_drivers[index].m_discs = discs;
    if (!discs) {
        print(g_infoLog, g_discsCleared);
        initDriverInfo(&m_header->m_drivers[index]);
    }
    endUpdate();
}

int CCdmNobssManagement::getPriority(unsigned index)
{
    if (index >= DriverCount) {
        REPORT(g_illegalIndex, -1, 790, index);
        return 0;
    }
    if (!m_header->m_drivers[index].m_discs)
        return 0;
    return m_header->m_drivers[index].m_priority;
}

static inline int either(int first, int second)
{
    return first | second;
}

int CCdmNobssManagement::getNextFile(unsigned index, int offset)
{
    if (offset >= 0) {
        int end = m_header->m_drivers[index].m_filesOffset + m_header->m_drivers[index].m_fileCount * sizeof(SCdmFile);
        offset = offset ? offset + (int)sizeof(SCdmFile) : m_header->m_drivers[index].m_filesOffset;
        if (either(offset <= 0, offset >= end))
            offset = -1;
    }
    return offset;
}

void CCdmNobssManagement::setDirectoryCount(unsigned disc, int count)
{
    if (disc >= DiscCount) {
        REPORT(g_illegalDisc, InvalidArgument, 923, disc, count);
        return;
    }
    if (m_header) {
        print(g_infoLog, g_setDirectoryCount, getDiscName(disc), count);
        beginUpdate();
        m_header->m_directoryCount[disc] = count;
        endUpdate();
    }
}

void CCdmNobssManagement::setData(unsigned index, char *data)
{
    if (index >= DriverCount) {
        REPORT(g_illegalIndex, -1, 972, index);
        return;
    }
    if (!data) {
        print(g_criticalLog, g_noData);
        return;
    }
    m_header->m_drivers[index].m_data = data;
}

char *CCdmNobssManagement::getDataAt(unsigned index, int offset)
{
    if (index >= DriverCount) {
        REPORT(g_illegalIndex, -1, 996, index);
        return 0;
    }
    if (offset < m_header->m_drivers[index].m_filesOffset || offset > m_header->m_drivers[index].m_size)
        return 0;
    return m_header->m_drivers[index].m_data + offset;
}

int CCdmNobssManagement::getNobssIndex(unsigned index, int *nobssIndex)
{
    int result = InvalidArgument;
    int isValid = index < DriverCount && nobssIndex;
    if (isValid) {
        *nobssIndex = m_header->m_drivers[index].m_nobssIndex;
        result = 0;
    }
    return result;
}

void CCdmNobssManagement::setPriority(unsigned index, int priority)
{
    if (index >= DriverCount) {
        REPORT(g_illegalIndex, -1, 1302, index);
        return;
    }
    if (priority < 0) {
        REPORT(g_illegalPriority, -1, 1308, priority);
        return;
    }
    m_header->m_drivers[index].m_priority = priority;
}

void CCdmNobssManagement::makeNamesRelative(unsigned index)
{
    char *data = getData(index);
    int offset = getFilesOffset(index);
    int count = getFileCount(index);
    SCdmFile *files = (SCdmFile *)(data + offset);
    for (int i = 0; i < count; i++, files++)
        files->m_name -= (int)data;
}

void CCdmNobssManagement::makeNamesAbsolute(unsigned index)
{
    char *data = getData(index);
    int offset = getFilesOffset(index);
    int count = getFileCount(index);
    SCdmFile *files = (SCdmFile *)(data + offset);
    for (int i = 0; i < count; i++, files++)
        files->m_name += (int)data;
}

int CCdmNobssManagement::collectGarbage()
{
    int i;
    int error = 0;
    int locked = lock(-1, g_garbageName);
    char *next = m_data;
    int isRunning;
    i = 0;
    do {
        if (!m_header->m_drivers[i].m_discs) {
            print(g_infoLog, g_driverWithoutOwner, i);
            for (int other = i + 1; other < DriverCount; other++) {
                if (m_header->m_drivers[other].m_discs) {
                    print(g_infoLog, g_nextDriver, other);
                    if (!m_header->m_drivers[i].m_data) {
                        int isMovable = m_header->m_drivers[other].m_data && next;
                        if (isMovable) {
                        SCdmDriverInfo moved;
                        print(g_infoLog, g_moveEntry, other, i);
                        makeNamesRelative(other);
                        initDriverInfo(&moved);
                        copyDriverInfo(&moved, &m_header->m_drivers[other]);
                        moved.m_data = next;
                        memmove(next, m_header->m_drivers[other].m_data, m_header->m_drivers[other].m_size);
                        initDriverInfo(&m_header->m_drivers[i]);
                        initDriverInfo(&m_header->m_drivers[other]);
                        copyDriverInfo(&m_header->m_drivers[i], &moved);
                        next = m_header->m_drivers[i].m_data + m_header->m_drivers[i].m_size;
                        error = moveDatabaseMemory(i, other);
                        m_header->m_drivers[i].m_nobssIndex = i;
                        makeNamesAbsolute(i);
                        m_header->m_drivers[i].m_checksum = calcChecksum(0, getData(i), getSize(i));
                        other = DriverCount;
                    }}
                }
            }
        } else {
            next = m_header->m_drivers[i].m_data + m_header->m_drivers[i].m_size;
        }
        i++;
        isRunning = i < DriverCount && !error;
    } while (isRunning);
    if (!error) {
        endUpdate();
        error = checkHeader();
    }
    if (locked >= 0)
        giveWriteAccess(&m_lock);
    if (error) {
        reportNobssChange();
        return NobssFailed;
    }
    return 0;
}

int CCdmNobssManagement::copyNobss(char *target, unsigned size)
{
    int isTargetMissing = !target || !size;
    if (isTargetMissing) {
        print(g_errorLog, g_copyArguments, target, size);
        return InvalidArgument;
    }
    const char *nobss = getMemoryStart();
    unsigned nobssSize = getMemorySize();
    int isNobssMissing = !nobss || !nobssSize;
    if (isNobssMissing) {
        print(g_errorLog, g_copyNobss, nobss, nobssSize);
        return InvalidArgument;
    }
    if (size < nobssSize) {
        print(g_errorLog, g_copyTooSmall, size, nobssSize);
        return InvalidArgument;
    }
    memcpy(target, nobss, nobssSize);
    return 0;
}

int CCdmNobssManagement::restoreNobss(const char *source, unsigned size)
{
    int isSourceMissing = !source || !size;
    if (isSourceMissing) {
        print(g_errorLog, g_restoreArguments, source, size);
        return InvalidArgument;
    }
    char *nobss = getMemoryStart();
    unsigned nobssSize = getMemorySize();
    int isNobssMissing = !nobss || !nobssSize;
    if (isNobssMissing) {
        print(g_errorLog, g_restoreNobss, nobss, nobssSize);
        return InvalidArgument;
    }
    if (nobssSize < size) {
        print(g_errorLog, g_restoreTooLarge, size, nobssSize);
        return InvalidArgument;
    }
    memcpy(nobss, source, nobssSize);
    return checkHeader();
}
